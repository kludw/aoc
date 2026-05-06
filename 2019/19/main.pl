#!/usr/bin/env perl
# https://adventofcode.com/2019/day/19
use strict;
use warnings;
use v5.34;

sub run {
    my ($prog, @inputs) = @_;
    my @mem = @$prog;
    my @outputs;
    my $ip = 0;
    my $rb = 0;
    my $get = sub {
        my ($i, $mode) = @_;
        my $v = $mem[$ip + $i] // 0;
        return $mode == 0 ? ($mem[$v] // 0) : $mode == 1 ? $v : ($mem[$rb + $v] // 0);
    };
    my $addr = sub {
        my ($i, $mode) = @_;
        my $v = $mem[$ip + $i];
        return $mode == 2 ? $rb + $v : $v;
    };
    while (1) {
        my $instr = $mem[$ip];
        my $op = $instr % 100;
        my ($m1, $m2, $m3) = (int($instr / 100) % 10, int($instr / 1000) % 10, int($instr / 10000) % 10);
        last if $op == 99;
        if ($op == 1) { $mem[$addr->(3, $m3)] = $get->(1, $m1) + $get->(2, $m2); $ip += 4 }
        elsif ($op == 2) { $mem[$addr->(3, $m3)] = $get->(1, $m1) * $get->(2, $m2); $ip += 4 }
        elsif ($op == 3) { $mem[$addr->(1, $m1)] = shift @inputs; $ip += 2 }
        elsif ($op == 4) { push @outputs, $get->(1, $m1); $ip += 2 }
        elsif ($op == 5) { $ip = $get->(1, $m1) != 0 ? $get->(2, $m2) : $ip + 3 }
        elsif ($op == 6) { $ip = $get->(1, $m1) == 0 ? $get->(2, $m2) : $ip + 3 }
        elsif ($op == 7) { $mem[$addr->(3, $m3)] = ($get->(1, $m1) < $get->(2, $m2)) ? 1 : 0; $ip += 4 }
        elsif ($op == 8) { $mem[$addr->(3, $m3)] = ($get->(1, $m1) == $get->(2, $m2)) ? 1 : 0; $ip += 4 }
        elsif ($op == 9) { $rb += $get->(1, $m1); $ip += 2 }
        else { die }
    }
    return @outputs;
}

sub beam {
    my ($prog, $x, $y) = @_;
    my @out = run($prog, $x, $y);
    return $out[0];
}

# space: O(1)
# time:  O(50^2 * intcode)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $count = 0;
    for my $y (0..49) {
        for my $x (0..49) {
            $count += beam(\@prog, $x, $y);
        }
    }
    return $count;
}

# space: O(1)
# time:  O(N * intcode)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $x = 0;
    for (my $y = 100; ; $y++) {
        $x++ while !beam(\@prog, $x, $y);
        if (beam(\@prog, $x + 99, $y - 99)) {
            return $x * 10000 + ($y - 99);
        }
    }
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
