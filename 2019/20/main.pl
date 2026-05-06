#!/usr/bin/env perl
# https://adventofcode.com/2019/day/20
use strict;
use warnings;
use v5.34;

sub parse_maze {
    my ($data) = @_;
    my @rows = split /\n/, $data;
    my $H = scalar @rows;
    my $W = 0;
    for my $r (@rows) { $W = length($r) if length($r) > $W }
    @rows = map { $_ . (' ' x ($W - length($_))) } @rows;
    my %portals;
    my %portal_at;
    for my $y (0..$H - 1) {
        for my $x (0..$W - 1) {
            my $ch = substr($rows[$y], $x, 1);
            next unless $ch =~ /[A-Z]/;
            for my $dir ([1, 0], [0, 1]) {
                my ($dx, $dy) = @$dir;
                next if $x + $dx >= $W || $y + $dy >= $H;
                my $ch2 = substr($rows[$y + $dy], $x + $dx, 1);
                if ($ch2 =~ /[A-Z]/) {
                    my $label = $ch . $ch2;
                    my ($px, $py);
                    if ($dx) {
                        if ($x - 1 >= 0 && substr($rows[$y], $x - 1, 1) eq '.') {
                            $px = $x - 1; $py = $y;
                        } else {
                            $px = $x + 2; $py = $y;
                        }
                    } else {
                        if ($y - 1 >= 0 && substr($rows[$y - 1], $x, 1) eq '.') {
                            $px = $x; $py = $y - 1;
                        } else {
                            $px = $x; $py = $y + 2;
                        }
                    }
                    my $is_outer = ($px <= 2 || $py <= 2 || $px >= $W - 3 || $py >= $H - 3);
                    push @{$portals{$label}}, [$px, $py, $is_outer];
                    $portal_at{"$px,$py"} = [$label, $is_outer];
                }
            }
        }
    }
    return (\@rows, \%portals, \%portal_at, $W, $H);
}

# space: O(maze)
# time:  O(maze)
sub p1 {
    my ($data) = @_;
    my ($rows, $portals, $portal_at, $W, $H) = parse_maze($data);
    my ($start) = @{$portals->{AA}};
    my ($end) = @{$portals->{ZZ}};
    my %dist = ("$start->[0],$start->[1]" => 0);
    my @q = ([$start->[0], $start->[1]]);
    while (@q) {
        my ($x, $y) = @{shift @q};
        my $d = $dist{"$x,$y"};
        return $d if $x == $end->[0] && $y == $end->[1];
        for my $dir ([1, 0], [-1, 0], [0, 1], [0, -1]) {
            my ($nx, $ny) = ($x + $dir->[0], $y + $dir->[1]);
            next if $nx < 0 || $ny < 0 || $nx >= $W || $ny >= $H;
            next unless substr($rows->[$ny], $nx, 1) eq '.';
            next if exists $dist{"$nx,$ny"};
            $dist{"$nx,$ny"} = $d + 1;
            push @q, [$nx, $ny];
        }
        if (my $info = $portal_at->{"$x,$y"}) {
            my ($label) = @$info;
            for my $p (@{$portals->{$label}}) {
                next if $p->[0] == $x && $p->[1] == $y;
                my $nk = "$p->[0],$p->[1]";
                next if exists $dist{$nk};
                $dist{$nk} = $d + 1;
                push @q, [$p->[0], $p->[1]];
            }
        }
    }
    return -1;
}

# space: O(maze * levels)
# time:  O(maze * levels)
sub p2 {
    my ($data) = @_;
    my ($rows, $portals, $portal_at, $W, $H) = parse_maze($data);
    my ($start) = @{$portals->{AA}};
    my ($end) = @{$portals->{ZZ}};
    my $start_key = "$start->[0],$start->[1],0";
    my %dist = ($start_key => 0);
    my @q = ([$start->[0], $start->[1], 0]);
    while (@q) {
        my ($x, $y, $lvl) = @{shift @q};
        my $d = $dist{"$x,$y,$lvl"};
        return $d if $x == $end->[0] && $y == $end->[1] && $lvl == 0;
        for my $dir ([1, 0], [-1, 0], [0, 1], [0, -1]) {
            my ($nx, $ny) = ($x + $dir->[0], $y + $dir->[1]);
            next if $nx < 0 || $ny < 0 || $nx >= $W || $ny >= $H;
            next unless substr($rows->[$ny], $nx, 1) eq '.';
            my $nk = "$nx,$ny,$lvl";
            next if exists $dist{$nk};
            $dist{$nk} = $d + 1;
            push @q, [$nx, $ny, $lvl];
        }
        if (my $info = $portal_at->{"$x,$y"}) {
            my ($label, $is_outer) = @$info;
            next if $label eq 'AA' || $label eq 'ZZ';
            my $new_lvl = $is_outer ? $lvl - 1 : $lvl + 1;
            next if $new_lvl < 0;
            for my $p (@{$portals->{$label}}) {
                next if $p->[0] == $x && $p->[1] == $y;
                my $nk = "$p->[0],$p->[1],$new_lvl";
                next if exists $dist{$nk};
                $dist{$nk} = $d + 1;
                push @q, [$p->[0], $p->[1], $new_lvl];
            }
        }
    }
    return -1;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/[\r\n]+\z//;  # only trim trailing newlines, preserve maze whitespace
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
