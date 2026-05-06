#!/usr/bin/env perl
# https://adventofcode.com/2019/day/9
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
        my $m1 = int($instr / 100) % 10;
        my $m2 = int($instr / 1000) % 10;
        my $m3 = int($instr / 10000) % 10;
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
        else { die "bad op $op at $ip" }
    }
    return @outputs;
}

# space: O(n)
# time:  O(steps)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my @out = run(\@prog, 1);
    return $out[-1];
}

# space: O(n)
# time:  O(steps)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my @out = run(\@prog, 2);
    return $out[-1];
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
