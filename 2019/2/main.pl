#!/usr/bin/env perl
# https://adventofcode.com/2019/day/2
use strict;
use warnings;
use v5.34;

sub run {
    my ($prog, $noun, $verb) = @_;
    my @mem = @$prog;
    $mem[1] = $noun; $mem[2] = $verb;
    my $ip = 0;
    while (1) {
        my $op = $mem[$ip];
        last if $op == 99;
        my ($a, $b, $c) = @mem[$ip+1, $ip+2, $ip+3];
        if ($op == 1) { $mem[$c] = $mem[$a] + $mem[$b] }
        elsif ($op == 2) { $mem[$c] = $mem[$a] * $mem[$b] }
        else { die "bad op $op" }
        $ip += 4;
    }
    return $mem[0];
}

# space: O(n)
# time:  O(n)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    return run(\@prog, 12, 2);
}

# space: O(n)
# time:  O(10000 * n)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    for my $n (0..99) {
        for my $v (0..99) {
            return 100 * $n + $v if run(\@prog, $n, $v) == 19690720;
        }
    }
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
