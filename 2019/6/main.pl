#!/usr/bin/env perl
# https://adventofcode.com/2019/day/6
use strict;
use warnings;
use v5.34;

sub parse {
    my ($data) = @_;
    my %parent;
    for my $line (split /\n/, $data) {
        my ($a, $b) = split /\)/, $line;
        $parent{$b} = $a;
    }
    return \%parent;
}

sub ancestors {
    my ($parent, $node) = @_;
    my @path;
    while (exists $parent->{$node}) {
        $node = $parent->{$node};
        push @path, $node;
    }
    return @path;
}

# space: O(n)
# time:  O(n^2)
sub p1 {
    my ($data) = @_;
    my $parent = parse($data);
    my $total = 0;
    for my $node (keys %$parent) {
        my $cur = $node;
        while (exists $parent->{$cur}) {
            $cur = $parent->{$cur};
            $total++;
        }
    }
    return $total;
}

# space: O(n)
# time:  O(n)
sub p2 {
    my ($data) = @_;
    my $parent = parse($data);
    my @a = ancestors($parent, 'YOU');
    my @b = ancestors($parent, 'SAN');
    my %a_idx = map { $a[$_] => $_ } 0..$#a;
    for my $i (0..$#b) {
        if (exists $a_idx{$b[$i]}) {
            return $a_idx{$b[$i]} + $i;
        }
    }
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
