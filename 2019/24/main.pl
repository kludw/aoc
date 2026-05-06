#!/usr/bin/env perl
# https://adventofcode.com/2019/day/24
use strict;
use warnings;
use v5.34;

sub bug_at { my ($grid, $r, $c) = @_; return 0 if $r < 0 || $c < 0 || $r > 4 || $c > 4; return $grid->[$r][$c] }

sub step_simple {
    my ($grid) = @_;
    my @new;
    for my $r (0..4) {
        for my $c (0..4) {
            my $n = bug_at($grid, $r-1, $c) + bug_at($grid, $r+1, $c) + bug_at($grid, $r, $c-1) + bug_at($grid, $r, $c+1);
            if ($grid->[$r][$c]) {
                $new[$r][$c] = ($n == 1) ? 1 : 0;
            } else {
                $new[$r][$c] = ($n == 1 || $n == 2) ? 1 : 0;
            }
        }
    }
    return \@new;
}

sub biodiversity {
    my ($grid) = @_;
    my $score = 0;
    for my $r (0..4) {
        for my $c (0..4) {
            $score |= 1 << ($r * 5 + $c) if $grid->[$r][$c];
        }
    }
    return $score;
}

sub parse_grid {
    my ($data) = @_;
    my @rows = split /\n/, $data;
    my @grid;
    for my $r (0..4) {
        for my $c (0..4) {
            $grid[$r][$c] = (substr($rows[$r], $c, 1) eq '#') ? 1 : 0;
        }
    }
    return \@grid;
}

# space: O(states)
# time:  O(states)
sub p1 {
    my ($data) = @_;
    my $grid = parse_grid($data);
    my %seen;
    while (1) {
        my $score = biodiversity($grid);
        return $score if $seen{$score}++;
        $grid = step_simple($grid);
    }
}

sub get_neighbors {
    my ($r, $c) = @_;
    my @res;
    for my $dir ([-1, 0], [1, 0], [0, -1], [0, 1]) {
        my ($dr, $dc) = @$dir;
        my ($nr, $nc) = ($r + $dr, $c + $dc);
        if ($nr < 0) { push @res, [-1, 1, 2] }
        elsif ($nr > 4) { push @res, [-1, 3, 2] }
        elsif ($nc < 0) { push @res, [-1, 2, 1] }
        elsif ($nc > 4) { push @res, [-1, 2, 3] }
        elsif ($nr == 2 && $nc == 2) {
            if ($dr == -1) { push @res, [1, 4, $_] for 0..4 }
            elsif ($dr == 1) { push @res, [1, 0, $_] for 0..4 }
            elsif ($dc == -1) { push @res, [1, $_, 4] for 0..4 }
            else { push @res, [1, $_, 0] for 0..4 }
        } else {
            push @res, [0, $nr, $nc];
        }
    }
    return @res;
}

# space: O(depth)
# time:  O(depth * 25 * minutes)
sub p2 {
    my ($data) = @_;
    my $grid = parse_grid($data);
    my %levels = (0 => $grid);
    for my $minute (1..200) {
        my @sorted = sort { $a <=> $b } keys %levels;
        $levels{$sorted[0] - 1} = [map { [(0) x 5] } 0..4];
        $levels{$sorted[-1] + 1} = [map { [(0) x 5] } 0..4];
        my %new;
        for my $d (keys %levels) {
            $new{$d} = [map { [(0) x 5] } 0..4];
        }
        for my $d (keys %levels) {
            for my $r (0..4) {
                for my $c (0..4) {
                    next if $r == 2 && $c == 2;
                    my $n = 0;
                    for my $nb (get_neighbors($r, $c)) {
                        my ($dz, $nr, $nc) = @$nb;
                        my $other = $levels{$d + $dz};
                        $n++ if $other && $other->[$nr][$nc];
                    }
                    if ($levels{$d}[$r][$c]) {
                        $new{$d}[$r][$c] = ($n == 1) ? 1 : 0;
                    } else {
                        $new{$d}[$r][$c] = ($n == 1 || $n == 2) ? 1 : 0;
                    }
                }
            }
        }
        %levels = %new;
    }
    my $total = 0;
    for my $d (keys %levels) {
        for my $r (0..4) {
            for my $c (0..4) {
                $total += $levels{$d}[$r][$c];
            }
        }
    }
    return $total;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
