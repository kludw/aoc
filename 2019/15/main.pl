#!/usr/bin/env perl
# https://adventofcode.com/2019/day/15
use strict;
use warnings;
use v5.34;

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
        else { die "bad op $op" }
    }
}

# Move droid command: 1=N, 2=S, 3=W, 4=E
my @DX = (0, 0, 0, -1, 1);
my @DY = (0, -1, 1, 0, 0);

sub send_cmd {
    my ($vm, $cmd) = @_;
    my @inp = ($cmd);
    while (1) {
        my @r = step($vm, \@inp);
        return $r[1] if $r[0] eq 'output';
        die "unexpected $r[0]" if $r[0] eq 'halt';
    }
}

sub explore {
    my ($prog) = @_;
    my $vm = new_vm($prog);
    my %map = ("0,0" => 1);
    my $oxygen;
    my $reverse = sub { my $d = shift; return $d == 1 ? 2 : $d == 2 ? 1 : $d == 3 ? 4 : 3 };
    # DFS with stack: each element = [x, y, [untried dirs], entry_dir]
    my @stack;
    push @stack, [0, 0, [1, 2, 3, 4], undef];
    while (@stack) {
        my $top = $stack[-1];
        my ($cx, $cy, $untried, $entry) = @$top;
        if (@$untried) {
            my $d = pop @$untried;
            my ($nx, $ny) = ($cx + $DX[$d], $cy + $DY[$d]);
            next if exists $map{"$nx,$ny"};
            my $r = send_cmd($vm, $d);
            $map{"$nx,$ny"} = $r;
            if ($r != 0) {
                $oxygen = "$nx,$ny" if $r == 2;
                push @stack, [$nx, $ny, [1, 2, 3, 4], $d];
            }
        } else {
            pop @stack;
            send_cmd($vm, $reverse->($entry)) if defined $entry;
        }
    }
    return (\%map, $oxygen);
}

sub bfs {
    my ($map, $start) = @_;
    my %dist = ($start => 0);
    my @q = ($start);
    while (@q) {
        my $cur = shift @q;
        my ($cx, $cy) = split /,/, $cur;
        for my $d (1..4) {
            my $nk = ($cx + $DX[$d]) . "," . ($cy + $DY[$d]);
            next if !exists $map->{$nk} || $map->{$nk} == 0;
            next if exists $dist{$nk};
            $dist{$nk} = $dist{$cur} + 1;
            push @q, $nk;
        }
    }
    return \%dist;
}

# space: O(map)
# time:  O(map)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my ($map, $oxygen) = explore(\@prog);
    my $d = bfs($map, "0,0");
    return $d->{$oxygen};
}

# space: O(map)
# time:  O(map)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my ($map, $oxygen) = explore(\@prog);
    my $d = bfs($map, $oxygen);
    my $max = 0;
    for my $v (values %$d) { $max = $v if $v > $max }
    return $max;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
