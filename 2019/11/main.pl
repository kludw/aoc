#!/usr/bin/env perl
# https://adventofcode.com/2019/day/11
use strict;
use warnings;
use v5.34;

sub new_vm {
    my ($prog) = @_;
    return { mem => [@$prog], ip => 0, rb => 0, halted => 0 };
}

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

sub paint {
    my ($prog, $start_color) = @_;
    my $vm = new_vm($prog);
    my %panels = ("0,0" => $start_color);
    my %painted;
    my ($x, $y, $dir) = (0, 0, 0);
    my @dx = (0, 1, 0, -1);
    my @dy = (-1, 0, 1, 0);
    while (!$vm->{halted}) {
        my $cur = $panels{"$x,$y"} // 0;
        my @inp = ($cur);
        my @r = step($vm, \@inp);
        if ($r[0] eq 'halt') { last }
        my $color = $r[1];
        @r = step($vm, \@inp);
        last if $r[0] eq 'halt';
        my $turn = $r[1];
        $panels{"$x,$y"} = $color;
        $painted{"$x,$y"} = 1;
        $dir = $turn == 0 ? ($dir + 3) % 4 : ($dir + 1) % 4;
        $x += $dx[$dir]; $y += $dy[$dir];
    }
    return (\%panels, \%painted);
}

# space: O(p)
# time:  O(steps)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my (undef, $painted) = paint(\@prog, 0);
    return scalar keys %$painted;
}

# space: O(p)
# time:  O(steps)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my ($panels) = paint(\@prog, 1);
    my (@xs, @ys);
    for my $k (keys %$panels) {
        next unless $panels->{$k};
        my ($x, $y) = split /,/, $k;
        push @xs, $x; push @ys, $y;
    }
    my ($minX, $maxX) = (sort { $a <=> $b } @xs)[0, -1];
    my ($minY, $maxY) = (sort { $a <=> $b } @ys)[0, -1];
    my $out = "\n";
    for my $y ($minY..$maxY) {
        for my $x ($minX..$maxX) {
            $out .= ($panels->{"$x,$y"} // 0) ? '#' : ' ';
        }
        $out .= "\n";
    }
    return $out;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
