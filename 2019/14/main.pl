#!/usr/bin/env perl
# https://adventofcode.com/2019/day/14
use strict;
use warnings;
use v5.34;

sub parse {
    my ($data) = @_;
    my %recipes;
    for my $line (split /\n/, $data) {
        my ($lhs, $rhs) = split / => /, $line;
        my ($q, $name) = ($rhs =~ /(\d+) (\w+)/);
        my @ings;
        for my $part (split /, /, $lhs) {
            my ($iq, $iname) = ($part =~ /(\d+) (\w+)/);
            push @ings, [$iq, $iname];
        }
        $recipes{$name} = [$q, \@ings];
    }
    return \%recipes;
}

sub ore_for {
    my ($recipes, $fuel) = @_;
    my %need = (FUEL => $fuel);
    my %surplus;
    while (1) {
        my $next;
        for my $k (keys %need) {
            next if $k eq 'ORE';
            if ($need{$k} > 0) { $next = $k; last }
        }
        last unless defined $next;
        my $required = $need{$next};
        delete $need{$next};
        if (($surplus{$next} // 0) >= $required) {
            $surplus{$next} -= $required;
            next;
        }
        $required -= ($surplus{$next} // 0);
        delete $surplus{$next};
        my ($batch_q, $ings) = @{$recipes->{$next}};
        my $batches = int(($required + $batch_q - 1) / $batch_q);
        my $produced = $batches * $batch_q;
        $surplus{$next} = $produced - $required;
        for my $ing (@$ings) {
            my ($iq, $iname) = @$ing;
            $need{$iname} = ($need{$iname} // 0) + $iq * $batches;
        }
    }
    return $need{ORE} // 0;
}

# space: O(n)
# time:  O(n)
sub p1 {
    my ($data) = @_;
    my $recipes = parse($data);
    return ore_for($recipes, 1);
}

# space: O(n)
# time:  O(n log)
sub p2 {
    my ($data) = @_;
    my $recipes = parse($data);
    my $TARGET = 1_000_000_000_000;
    my $lo = 1;
    my $hi = 100_000_000;
    while ($lo < $hi) {
        my $mid = int(($lo + $hi + 1) / 2);
        if (ore_for($recipes, $mid) <= $TARGET) {
            $lo = $mid;
        } else {
            $hi = $mid - 1;
        }
    }
    return $lo;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
