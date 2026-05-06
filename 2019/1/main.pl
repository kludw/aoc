#!/usr/bin/env perl
# https://adventofcode.com/2019/day/1
use strict;
use warnings;
use v5.34;

sub fuel { my $m = shift; return int($m / 3) - 2; }

# space: O(1)
# time:  O(n)
sub p1 {
    my ($data) = @_;
    my $sum = 0;
    $sum += fuel($_) for split /\n/, $data;
    return $sum;
}

# space: O(1)
# time:  O(n log m)
sub p2 {
    my ($data) = @_;
    my $sum = 0;
    for my $m (split /\n/, $data) {
        my $f = fuel($m);
        while ($f > 0) { $sum += $f; $f = fuel($f); }
    }
    return $sum;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
