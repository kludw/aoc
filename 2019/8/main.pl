#!/usr/bin/env perl
# https://adventofcode.com/2019/day/8
use strict;
use warnings;
use v5.34;

my $W = 25;
my $H = 6;
my $LAYER = $W * $H;

# space: O(n)
# time:  O(n)
sub p1 {
    my ($data) = @_;
    my $best;
    my $best_zeros = 1e18;
    for (my $i = 0; $i < length($data); $i += $LAYER) {
        my $layer = substr($data, $i, $LAYER);
        my $zeros = ($layer =~ tr/0/0/);
        if ($zeros < $best_zeros) {
            $best_zeros = $zeros;
            my $ones = ($layer =~ tr/1/1/);
            my $twos = ($layer =~ tr/2/2/);
            $best = $ones * $twos;
        }
    }
    return $best;
}

# space: O(n)
# time:  O(n)
sub p2 {
    my ($data) = @_;
    my @final = (2) x $LAYER;
    for (my $i = 0; $i < length($data); $i += $LAYER) {
        for my $j (0..$LAYER - 1) {
            if ($final[$j] == 2) {
                $final[$j] = substr($data, $i + $j, 1);
            }
        }
    }
    my $out = "\n";
    for my $r (0..$H - 1) {
        for my $c (0..$W - 1) {
            $out .= $final[$r * $W + $c] eq '1' ? '#' : ' ';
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
