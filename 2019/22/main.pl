#!/usr/bin/env perl
# https://adventofcode.com/2019/day/22
use strict;
use warnings;
use v5.34;

use Math::BigInt try => 'GMP';

sub compose {
    my ($a1, $b1, $a2, $b2, $n) = @_;
    my $a = ($a2 * $a1) % $n;
    my $b = ($a2 * $b1 + $b2) % $n;
    return ($a, $b);
}

sub apply_shuffles {
    my ($data, $n) = @_;
    my $a = Math::BigInt->new(1);
    my $b = Math::BigInt->new(0);
    for my $line (split /\n/, $data) {
        my ($na, $nb);
        if ($line eq 'deal into new stack') {
            $na = Math::BigInt->new(-1);
            $nb = $n - 1;
        } elsif ($line =~ /^cut (-?\d+)$/) {
            $na = Math::BigInt->new(1);
            $nb = Math::BigInt->new(-$1);
        } elsif ($line =~ /^deal with increment (\d+)$/) {
            $na = Math::BigInt->new($1);
            $nb = Math::BigInt->new(0);
        } else { die "bad: $line" }
        ($a, $b) = compose($a, $b, $na, $nb, $n);
    }
    return ($a % $n, $b % $n);
}

# space: O(1)
# time:  O(n)
sub p1 {
    my ($data) = @_;
    my $n = Math::BigInt->new(10007);
    my ($a, $b) = apply_shuffles($data, $n);
    return (($a * 2019 + $b) % $n)->numify;
}

# space: O(1)
# time:  O(n log)
sub p2 {
    my ($data) = @_;
    my $n = Math::BigInt->new('119315717514047');
    my $iters = Math::BigInt->new('101741582076661');
    my ($a, $b) = apply_shuffles($data, $n);
    my $aK = $a->copy->bmodpow($iters, $n);
    my $denom = ($a - 1) % $n;
    my $denom_inv = $denom->copy->bmodinv($n);
    my $bSum = ($aK - 1) * $denom_inv % $n;
    my $A = $aK;
    my $B = ($b * $bSum) % $n;
    my $A_inv = $A->copy->bmodinv($n);
    my $x = ((Math::BigInt->new(2020) - $B) * $A_inv) % $n;
    return "$x";
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
