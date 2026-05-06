#!/usr/bin/env perl
# https://adventofcode.com/2019/day/25
use strict;
use warnings;
use v5.34;

use Storable qw(dclone);

sub new_vm { my ($p) = @_; return { mem => [@$p], ip => 0, rb => 0, halted => 0 } }

sub step {
    my ($vm, $inputs) = @_;
    my $mem = $vm->{mem};
    my $get = sub {
        my ($i, $mode) = @_;
        my $v = $mem->[$vm->{ip} + $i] // 0;
        return $mode == 0 ? ($mem->[$v] // 0) : $mode == 1 ? $v : ($mem->[$vm->{rb} + $v] // 0);
    };
    my $addr = sub {
        my ($i, $mode) = @_;
        my $v = $mem->[$vm->{ip} + $i];
        return $mode == 2 ? $vm->{rb} + $v : $v;
    };
    while (1) {
        my $instr = $mem->[$vm->{ip}];
        my $op = $instr % 100;
        my ($m1, $m2, $m3) = (int($instr / 100) % 10, int($instr / 1000) % 10, int($instr / 10000) % 10);
        if ($op == 99) { $vm->{halted} = 1; return ('halt'); }
        elsif ($op == 1) { $mem->[$addr->(3, $m3)] = $get->(1, $m1) + $get->(2, $m2); $vm->{ip} += 4 }
        elsif ($op == 2) { $mem->[$addr->(3, $m3)] = $get->(1, $m1) * $get->(2, $m2); $vm->{ip} += 4 }
        elsif ($op == 3) {
            return ('input') unless @$inputs;
            $mem->[$addr->(1, $m1)] = shift @$inputs; $vm->{ip} += 2;
        }
        elsif ($op == 4) { my $v = $get->(1, $m1); $vm->{ip} += 2; return ('output', $v); }
        elsif ($op == 5) { $vm->{ip} = $get->(1, $m1) != 0 ? $get->(2, $m2) : $vm->{ip} + 3 }
        elsif ($op == 6) { $vm->{ip} = $get->(1, $m1) == 0 ? $get->(2, $m2) : $vm->{ip} + 3 }
        elsif ($op == 7) { $mem->[$addr->(3, $m3)] = ($get->(1, $m1) < $get->(2, $m2)) ? 1 : 0; $vm->{ip} += 4 }
        elsif ($op == 8) { $mem->[$addr->(3, $m3)] = ($get->(1, $m1) == $get->(2, $m2)) ? 1 : 0; $vm->{ip} += 4 }
        elsif ($op == 9) { $vm->{rb} += $get->(1, $m1); $vm->{ip} += 2 }
        else { die }
    }
}

sub get_output {
    my ($vm, $inputs) = @_;
    my $out = '';
    while (!$vm->{halted}) {
        my @r = step($vm, $inputs);
        if ($r[0] eq 'output') { $out .= chr($r[1]) }
        else { last }
    }
    return $out;
}

sub send_cmd {
    my ($vm, $cmd) = @_;
    my @inp = map { ord } split //, $cmd . "\n";
    return get_output($vm, \@inp);
}

my %BAD = map { $_ => 1 } (
    'photons', 'infinite loop', 'escape pod', 'giant electromagnet', 'molten lava',
);

sub parse_room {
    my ($text) = @_;
    my %info;
    if ($text =~ /== ([^=]+) ==/) { $info{name} = $1; $info{name} =~ s/\s+$//; }
    if ($text =~ /Doors here lead:\n((?:- \w+\n)+)/) {
        $info{doors} = [$1 =~ /- (\w+)/g];
    }
    if ($text =~ /Items here:\n((?:- [^\n]+\n)+)/) {
        $info{items} = [$1 =~ /- ([^\n]+)/g];
    }
    return \%info;
}

sub explore {
    my ($prog) = @_;
    my $vm = new_vm($prog);
    my $initial = get_output($vm, []);
    my %visited;
    my @collected;
    my @path_to_checkpoint;
    my @cur_path;
    my $found_cp = 0;

    my %opp = (north => 'south', south => 'north', east => 'west', west => 'east');

    my $visit;
    $visit = sub {
        my ($room_text) = @_;
        my $info = parse_room($room_text);
        my $name = $info->{name} // '';
        return if $visited{$name}++;
        if ($name eq 'Security Checkpoint') {
            @path_to_checkpoint = @cur_path;
            $found_cp = 1;
            return;  # don't enter further; caller will back out
        }
        for my $item (@{$info->{items} // []}) {
            next if $BAD{$item};
            send_cmd($vm, "take $item");
            push @collected, $item;
        }
        for my $dir (@{$info->{doors} // []}) {
            push @cur_path, $dir;
            my $out = send_cmd($vm, $dir);
            if ($out =~ /== ([^=]+) ==/) {
                my $new_name = $1; $new_name =~ s/\s+$//;
                if ($new_name eq 'Security Checkpoint') {
                    @path_to_checkpoint = @cur_path;
                    $visited{$new_name} = 1;
                } elsif (!$visited{$new_name}) {
                    $visit->($out);
                }
                # back out (either because we entered new/visited room, or returned from recursion)
                send_cmd($vm, $opp{$dir});
            }
            pop @cur_path;
        }
    };

    $visit->($initial);
    return unless @path_to_checkpoint;
    for my $dir (@path_to_checkpoint) {
        send_cmd($vm, $dir);
    }
    my $checkpoint_vm = dclone($vm);

    my $cp_room = send_cmd(dclone($checkpoint_vm), 'inv');
    # Get doors from checkpoint by re-issuing one of original explorations
    # Simpler: probe each direction
    my $forward_dir;
    for my $dir (qw(north south east west)) {
        my $clone = dclone($checkpoint_vm);
        my $out = send_cmd($clone, $dir);
        if ($out =~ /Pressure-Sensitive Floor/) {
            $forward_dir = $dir;
            last;
        }
    }
    return unless defined $forward_dir;

    my $n = scalar @collected;
    for my $mask (0 .. (1 << $n) - 1) {
        my $clone = dclone($checkpoint_vm);
        for my $i (0..$n - 1) {
            send_cmd($clone, "drop $collected[$i]");
        }
        for my $i (0..$n - 1) {
            if ($mask & (1 << $i)) {
                send_cmd($clone, "take $collected[$i]");
            }
        }
        my $out = send_cmd($clone, $forward_dir);
        if ($out =~ /typing (\d+)/) {
            return $1;
        }
    }
    return 'failed';
}

# space: O(map)
# time:  O(map * 2^items)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    return explore(\@prog);
}

sub p2 { return undef }

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
