#!/usr/bin/env perl
# https://adventofcode.com/2019/day/16
use strict;
use warnings;
use v5.34;

# space: O(n)
# time:  O(phases * n^2)
sub p1 {
    my ($data) = @_;
    my @s = split //, $data;
    my $n = scalar @s;
    for my $phase (1..100) {
        my @new;
        for my $out (0..$n - 1) {
            my $sum = 0;
            my $i = $out;
            my $sign = 1;
            while ($i < $n) {
                my $end = $i + $out + 1;
                $end = $n if $end > $n;
                for my $j ($i..$end - 1) { $sum += $s[$j] * $sign }
                $i = $end + ($out + 1);
                $sign = -$sign;
            }
            push @new, abs($sum) % 10;
        }
        @s = @new;
    }
    return join '', @s[0..7];
}

# space: O(N)
# time:  O(phases * N) where N = 10000 * n - offset
sub p2 {
    my ($data) = @_;
    my @s = split //, $data;
    my $offset = substr($data, 0, 7) + 0;
    my $total = scalar(@s) * 10000;
    my @tail;
    for my $i ($offset..$total - 1) {
        push @tail, $s[$i % scalar(@s)];
    }
    for my $phase (1..100) {
        my $sum = 0;
        for my $i (reverse 0..$#tail) {
            $sum = ($sum + $tail[$i]) % 10;
            $tail[$i] = $sum;
        }
    }
    return join '', @tail[0..7];
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
