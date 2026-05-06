#!/usr/bin/env perl
# https://adventofcode.com/2019/day/18
use strict;
use warnings;
use v5.34;

use List::Util qw(min);

# Tiny binary min-heap (sorted by [priority, ...]).
sub heap_push {
    my ($heap, $item) = @_;
    push @$heap, $item;
    my $i = $#$heap;
    while ($i > 0) {
        my $p = ($i - 1) >> 1;
        last if $heap->[$p][0] <= $heap->[$i][0];
        @$heap[$p, $i] = @$heap[$i, $p];
        $i = $p;
    }
}
sub heap_pop {
    my ($heap) = @_;
    my $top = $heap->[0];
    my $last = pop @$heap;
    if (@$heap) {
        $heap->[0] = $last;
        my $i = 0;
        my $n = scalar @$heap;
        while (1) {
            my $l = 2 * $i + 1;
            my $r = 2 * $i + 2;
            my $smallest = $i;
            $smallest = $l if $l < $n && $heap->[$l][0] < $heap->[$smallest][0];
            $smallest = $r if $r < $n && $heap->[$r][0] < $heap->[$smallest][0];
            last if $smallest == $i;
            @$heap[$i, $smallest] = @$heap[$smallest, $i];
            $i = $smallest;
        }
    }
    return $top;
}

sub bfs_keys {
    my ($grid, $sx, $sy) = @_;
    my %result;
    my @q = ([$sx, $sy, 0, 0]);
    my %seen = ("$sx,$sy" => 1);
    while (@q) {
        my ($x, $y, $d, $req) = @{shift @q};
        for my $dir ([0, 1], [0, -1], [1, 0], [-1, 0]) {
            my ($nx, $ny) = ($x + $dir->[0], $y + $dir->[1]);
            my $row = $grid->[$ny];
            next unless defined $row;
            next if $nx < 0 || $nx >= length($row);
            my $ch = substr($row, $nx, 1);
            next if $ch eq '#';
            next if $seen{"$nx,$ny"};
            $seen{"$nx,$ny"} = 1;
            my $nreq = $req;
            $nreq |= (1 << (ord(lc $ch) - ord('a'))) if $ch =~ /[A-Z]/;
            if ($ch =~ /[a-z]/) {
                $result{$ch} = [$d + 1, $nreq];
            }
            push @q, [$nx, $ny, $d + 1, $nreq];
        }
    }
    return \%result;
}

sub solve {
    my ($grid, @starts) = @_;
    my %all_keys;
    for my $y (0..$#$grid) {
        for my $x (0..length($grid->[$y]) - 1) {
            my $ch = substr($grid->[$y], $x, 1);
            $all_keys{$ch} = [$x, $y] if $ch =~ /[a-z]/;
        }
    }
    my $all_mask = 0;
    $all_mask |= (1 << (ord($_) - ord('a'))) for keys %all_keys;
    my %adj;
    for my $i (0..$#starts) {
        $adj{"\@$i"} = bfs_keys($grid, @{$starts[$i]});
    }
    for my $k (keys %all_keys) {
        $adj{$k} = bfs_keys($grid, @{$all_keys{$k}});
    }
    my $start_pos = join(',', map { "\@$_" } 0..$#starts);
    my $start_state = "$start_pos|0";
    my %dist = ($start_state => 0);
    my @heap;
    heap_push(\@heap, [0, $start_state]);
    while (@heap) {
        my $node = heap_pop(\@heap);
        my ($d, $cur) = @$node;
        next if $d > $dist{$cur};
        my ($poss, $mask_str) = split /\|/, $cur;
        my $mask = $mask_str + 0;
        return $d if $mask == $all_mask;
        my @positions = split /,/, $poss;
        for my $i (0..$#positions) {
            my $pos = $positions[$i];
            my $reach = $adj{$pos};
            for my $k (keys %$reach) {
                my $bit = 1 << (ord($k) - ord('a'));
                next if $mask & $bit;
                my ($kd, $req) = @{$reach->{$k}};
                next if ($req & $mask) != $req;
                my @new_pos = @positions;
                $new_pos[$i] = $k;
                my $new_state = join(',', @new_pos) . '|' . ($mask | $bit);
                my $nd = $d + $kd;
                if (!exists $dist{$new_state} || $dist{$new_state} > $nd) {
                    $dist{$new_state} = $nd;
                    heap_push(\@heap, [$nd, $new_state]);
                }
            }
        }
    }
    return -1;
}

sub find_starts {
    my ($grid) = @_;
    my @starts;
    for my $y (0..$#$grid) {
        for my $x (0..length($grid->[$y]) - 1) {
            push @starts, [$x, $y] if substr($grid->[$y], $x, 1) eq '@';
        }
    }
    return @starts;
}

# space: O(states)
# time:  O(states * log)
sub p1 {
    my ($data) = @_;
    my @grid = split /\n/, $data;
    my @starts = find_starts(\@grid);
    return solve(\@grid, @starts);
}

# space: O(states)
# time:  O(states * log)
sub p2 {
    my ($data) = @_;
    my @grid = split /\n/, $data;
    my @starts = find_starts(\@grid);
    my ($sx, $sy) = @{$starts[0]};
    for my $dy (-1..1) {
        for my $dx (-1..1) {
            my $ch = ($dx == 0 || $dy == 0) ? '#' : '@';
            substr($grid[$sy + $dy], $sx + $dx, 1) = $ch;
        }
    }
    @starts = find_starts(\@grid);
    return solve(\@grid, @starts);
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
