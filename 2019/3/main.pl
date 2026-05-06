#!/usr/bin/env perl
# https://adventofcode.com/2019/day/3
use strict;
use warnings;
use v5.34;

my %DX = (R => 1, L => -1, U => 0, D => 0);
my %DY = (R => 0, L => 0, U => -1, D => 1);

sub trace {
    my ($wire) = @_;
    my %steps;
    my ($x, $y, $s) = (0, 0, 0);
    for my $move (split /,/, $wire) {
        my ($d, $n) = ($move =~ /^([RLUD])(\d+)$/);
        for (1..$n) {
            $x += $DX{$d}; $y += $DY{$d}; $s++;
            $steps{"$x,$y"} //= $s;
        }
    }
    return \%steps;
}

# space: O(n)
# time:  O(n)
sub p1 {
    my ($data) = @_;
    my @wires = split /\n/, $data;
    my $a = trace($wires[0]);
    my $b = trace($wires[1]);
    my $best = 1e18;
    for my $k (keys %$a) {
        next unless exists $b->{$k};
        my ($x, $y) = split /,/, $k;
        my $d = abs($x) + abs($y);
        $best = $d if $d < $best;
    }
    return $best;
}

# space: O(n)
# time:  O(n)
sub p2 {
    my ($data) = @_;
    my @wires = split /\n/, $data;
    my $a = trace($wires[0]);
    my $b = trace($wires[1]);
    my $best = 1e18;
    for my $k (keys %$a) {
        next unless exists $b->{$k};
        my $s = $a->{$k} + $b->{$k};
        $best = $s if $s < $best;
    }
    return $best;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
