#!/usr/bin/env perl
# https://adventofcode.com/2019/day/10
use strict;
use warnings;
use v5.34;

sub asteroids {
    my ($data) = @_;
    my @ast;
    my @rows = split /\n/, $data;
    for my $y (0..$#rows) {
        for my $x (0..length($rows[$y]) - 1) {
            push @ast, [$x, $y] if substr($rows[$y], $x, 1) eq '#';
        }
    }
    return @ast;
}

sub angle {
    my ($from, $to) = @_;
    # atan2 with y axis flipped (north=0), clockwise
    my $dx = $to->[0] - $from->[0];
    my $dy = $to->[1] - $from->[1];
    my $a = atan2($dx, -$dy);
    $a += 2 * 3.141592653589793 if $a < 0;
    return $a;
}

sub visible {
    my ($from, $asts) = @_;
    my %angles;
    for my $a (@$asts) {
        next if $a->[0] == $from->[0] && $a->[1] == $from->[1];
        $angles{angle($from, $a)} = 1;
    }
    return scalar keys %angles;
}

sub best_station {
    my (@asts) = @_;
    my ($best, $best_pos) = (0, undef);
    for my $a (@asts) {
        my $v = visible($a, \@asts);
        if ($v > $best) { $best = $v; $best_pos = $a }
    }
    return ($best, $best_pos);
}

# space: O(n)
# time:  O(n^2)
sub p1 {
    my ($data) = @_;
    my @asts = asteroids($data);
    my ($best, $pos) = best_station(@asts);
    return $best;
}

# space: O(n)
# time:  O(n^2 log n)
sub p2 {
    my ($data) = @_;
    my @asts = asteroids($data);
    my (undef, $pos) = best_station(@asts);
    my %by_angle;
    for my $a (@asts) {
        next if $a->[0] == $pos->[0] && $a->[1] == $pos->[1];
        my $ang = angle($pos, $a);
        my $dist = abs($a->[0] - $pos->[0]) + abs($a->[1] - $pos->[1]);
        push @{$by_angle{$ang}}, [$dist, $a];
    }
    for my $g (values %by_angle) {
        @$g = sort { $a->[0] <=> $b->[0] } @$g;
    }
    my @sorted_angles = sort { $a <=> $b } keys %by_angle;
    my $count = 0;
    while (1) {
        for my $ang (@sorted_angles) {
            my $g = $by_angle{$ang};
            next unless @$g;
            my $a = (shift @$g)->[1];
            $count++;
            return $a->[0] * 100 + $a->[1] if $count == 200;
        }
    }
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
