#!/usr/bin/env perl
# https://adventofcode.com/2019/day/4
use strict;
use warnings;
use v5.34;

sub valid {
    my ($n, $exact) = @_;
    my @d = split //, $n;
    for my $i (1..$#d) { return 0 if $d[$i] < $d[$i-1] }
    # Find runs
    my %runs;
    my $i = 0;
    while ($i < @d) {
        my $j = $i;
        $j++ while $j < @d && $d[$j] == $d[$i];
        $runs{$j - $i}++;
        $i = $j;
    }
    return $exact ? exists $runs{2} : (grep { $_ >= 2 } keys %runs) > 0;
}

# space: O(1)
# time:  O(R)
sub p1 {
    my ($data) = @_;
    my ($lo, $hi) = split /-/, $data;
    my $count = 0;
    for my $n ($lo..$hi) { $count++ if valid($n, 0) }
    return $count;
}

# space: O(1)
# time:  O(R)
sub p2 {
    my ($data) = @_;
    my ($lo, $hi) = split /-/, $data;
    my $count = 0;
    for my $n ($lo..$hi) { $count++ if valid($n, 1) }
    return $count;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
