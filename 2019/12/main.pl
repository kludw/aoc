#!/usr/bin/env perl
# https://adventofcode.com/2019/day/12
use strict;
use warnings;
use v5.34;

sub parse {
    my ($data) = @_;
    my @moons;
    for my $line (split /\n/, $data) {
        my @nums = ($line =~ /-?\d+/g);
        push @moons, [$nums[0], $nums[1], $nums[2], 0, 0, 0];
    }
    return @moons;
}

sub step {
    my ($moons) = @_;
    my $n = scalar @$moons;
    for my $i (0..$n-1) {
        for my $j (0..$n-1) {
            next if $i == $j;
            for my $k (0..2) {
                my $diff = $moons->[$j][$k] - $moons->[$i][$k];
                $moons->[$i][$k+3] += ($diff > 0 ? 1 : $diff < 0 ? -1 : 0);
            }
        }
    }
    for my $m (@$moons) {
        $m->[0] += $m->[3]; $m->[1] += $m->[4]; $m->[2] += $m->[5];
    }
}

sub gcd { my ($a, $b) = @_; ($a, $b) = ($b, $a % $b) while $b; return $a }
sub lcm { my ($a, $b) = @_; return $a * $b / gcd($a, $b) }

# space: O(n)
# time:  O(steps * n^2)
sub p1 {
    my ($data) = @_;
    my @moons = parse($data);
    step(\@moons) for 1..1000;
    my $total = 0;
    for my $m (@moons) {
        my $pe = abs($m->[0]) + abs($m->[1]) + abs($m->[2]);
        my $ke = abs($m->[3]) + abs($m->[4]) + abs($m->[5]);
        $total += $pe * $ke;
    }
    return $total;
}

# space: O(n)
# time:  O(cycle * n^2)
sub p2 {
    my ($data) = @_;
    my @moons = parse($data);
    my @initial = map { [@$_] } @moons;
    my @cycles = (0, 0, 0);
    my $t = 0;
    while (grep { $_ == 0 } @cycles) {
        step(\@moons);
        $t++;
        for my $axis (0..2) {
            next if $cycles[$axis];
            my $matches = 1;
            for my $i (0..$#moons) {
                if ($moons[$i][$axis] != $initial[$i][$axis] || $moons[$i][$axis+3] != $initial[$i][$axis+3]) {
                    $matches = 0; last;
                }
            }
            $cycles[$axis] = $t if $matches;
        }
    }
    return lcm(lcm($cycles[0], $cycles[1]), $cycles[2]);
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
