#!/usr/bin/env perl
# https://adventofcode.com/2019/day/17
use strict;
use warnings;
use v5.34;

sub new_vm { my ($p) = @_; return { mem => [@$p], ip => 0, rb => 0, halted => 0 } }

sub step {
    my ($vm, $inputs) = @_;
    my $mem = $vm->{mem};
    my $get = sub {
        my ($i, $mode) = @_;
        my $v = $mem->[$vm->{ip} + $i] // 0;
        return $mode == 0 ? ($mem->[$v] // 0) : $mode == 1 ? $v : ($mem->[$vm->{rb} + $v] // 0);
    };
    my $addr = sub {
        my ($i, $mode) = @_;
        my $v = $mem->[$vm->{ip} + $i];
        return $mode == 2 ? $vm->{rb} + $v : $v;
    };
    while (1) {
        my $instr = $mem->[$vm->{ip}];
        my $op = $instr % 100;
        my ($m1, $m2, $m3) = (int($instr / 100) % 10, int($instr / 1000) % 10, int($instr / 10000) % 10);
        if ($op == 99) { $vm->{halted} = 1; return ('halt'); }
        elsif ($op == 1) { $mem->[$addr->(3, $m3)] = $get->(1, $m1) + $get->(2, $m2); $vm->{ip} += 4 }
        elsif ($op == 2) { $mem->[$addr->(3, $m3)] = $get->(1, $m1) * $get->(2, $m2); $vm->{ip} += 4 }
        elsif ($op == 3) {
            return ('input') unless @$inputs;
            $mem->[$addr->(1, $m1)] = shift @$inputs; $vm->{ip} += 2;
        }
        elsif ($op == 4) { my $v = $get->(1, $m1); $vm->{ip} += 2; return ('output', $v); }
        elsif ($op == 5) { $vm->{ip} = $get->(1, $m1) != 0 ? $get->(2, $m2) : $vm->{ip} + 3 }
        elsif ($op == 6) { $vm->{ip} = $get->(1, $m1) == 0 ? $get->(2, $m2) : $vm->{ip} + 3 }
        elsif ($op == 7) { $mem->[$addr->(3, $m3)] = ($get->(1, $m1) < $get->(2, $m2)) ? 1 : 0; $vm->{ip} += 4 }
        elsif ($op == 8) { $mem->[$addr->(3, $m3)] = ($get->(1, $m1) == $get->(2, $m2)) ? 1 : 0; $vm->{ip} += 4 }
        elsif ($op == 9) { $vm->{rb} += $get->(1, $m1); $vm->{ip} += 2 }
        else { die "bad op $op" }
    }
}

sub get_grid {
    my (@prog) = @_;
    my $vm = new_vm(\@prog);
    my @inp;
    my @rows;
    my $row = '';
    while (!$vm->{halted}) {
        my @r = step($vm, \@inp);
        last if $r[0] eq 'halt';
        if ($r[1] == 10) {
            push @rows, $row if length $row;
            $row = '';
        } else {
            $row .= chr($r[1]);
        }
    }
    return \@rows;
}

# space: O(grid)
# time:  O(grid)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $rows = get_grid(@prog);
    my $sum = 0;
    for my $y (1..$#$rows - 1) {
        for my $x (1..length($rows->[$y]) - 2) {
            if (substr($rows->[$y], $x, 1) eq '#'
                && substr($rows->[$y-1], $x, 1) eq '#'
                && substr($rows->[$y+1], $x, 1) eq '#'
                && substr($rows->[$y], $x-1, 1) eq '#'
                && substr($rows->[$y], $x+1, 1) eq '#') {
                $sum += $x * $y;
            }
        }
    }
    return $sum;
}

sub trace_path {
    my ($rows) = @_;
    my ($x, $y, $dir);
    for my $r (0..$#$rows) {
        for my $c (0..length($rows->[$r]) - 1) {
            my $ch = substr($rows->[$r], $c, 1);
            if ($ch =~ /[\^v<>]/) { $x = $c; $y = $r; $dir = $ch }
        }
    }
    my %dir_map = ('^' => [0, -1], 'v' => [0, 1], '<' => [-1, 0], '>' => [1, 0]);
    my %left = ('^' => '<', 'v' => '>', '<' => 'v', '>' => '^');
    my %right = ('^' => '>', 'v' => '<', '<' => '^', '>' => 'v');
    my $is_scaffold = sub {
        my ($cx, $cy) = @_;
        return 0 if $cy < 0 || $cy > $#$rows || $cx < 0 || $cx >= length($rows->[$cy]);
        return substr($rows->[$cy], $cx, 1) eq '#';
    };
    my @path;
    while (1) {
        my ($dx, $dy) = @{$dir_map{$dir}};
        my $steps = 0;
        while ($is_scaffold->($x + $dx, $y + $dy)) {
            $x += $dx; $y += $dy; $steps++;
        }
        push @path, $steps if $steps > 0;
        my ($ldx, $ldy) = @{$dir_map{$left{$dir}}};
        my ($rdx, $rdy) = @{$dir_map{$right{$dir}}};
        if ($is_scaffold->($x + $ldx, $y + $ldy)) {
            push @path, 'L'; $dir = $left{$dir};
        } elsif ($is_scaffold->($x + $rdx, $y + $rdy)) {
            push @path, 'R'; $dir = $right{$dir};
        } else {
            last;
        }
    }
    return @path;
}

# Compress path tokens into A,B,C routines and main sequence
sub compress {
    my (@tokens) = @_;
    my $tok_at = sub {
        my ($i, $len) = @_;
        return undef if $i + $len > scalar @tokens;
        return join ',', @tokens[$i..$i + $len - 1];
    };
    # Try all routine lengths for A, B, C
    for my $a_len (1..10) {
        my $A = $tok_at->(0, $a_len);
        next unless defined $A;
        next if length($A) > 20;
        my @ai = match_indices(\@tokens, $A);
        my $first_unmatched = first_unmatched_idx(\@tokens, [$A]);
        next unless defined $first_unmatched;
        for my $b_len (1..10) {
            my $B = $tok_at->($first_unmatched, $b_len);
            next unless defined $B;
            next if length($B) > 20 || $B eq $A;
            my $second_unmatched = first_unmatched_idx(\@tokens, [$A, $B]);
            next unless defined $second_unmatched;
            for my $c_len (1..10) {
                my $C = $tok_at->($second_unmatched, $c_len);
                next unless defined $C;
                next if length($C) > 20 || $C eq $A || $C eq $B;
                my $main = sequence_match(\@tokens, [$A, $B, $C]);
                next unless defined $main;
                next if length($main) > 20;
                return ($main, $A, $B, $C);
            }
        }
    }
    return;
}

sub match_indices {
    my ($tokens, $routine) = @_;
    my @rtoks = split /,/, $routine;
    my @indices;
    for my $i (0..$#$tokens - $#rtoks) {
        my $match = 1;
        for my $j (0..$#rtoks) {
            if ($tokens->[$i + $j] ne $rtoks[$j]) { $match = 0; last }
        }
        push @indices, $i if $match;
    }
    return @indices;
}

sub first_unmatched_idx {
    my ($tokens, $routines) = @_;
    my $i = 0;
    OUTER: while ($i < @$tokens) {
        for my $r (@$routines) {
            my @rtoks = split /,/, $r;
            my $match = 1;
            for my $j (0..$#rtoks) {
                if ($i + $j >= @$tokens || $tokens->[$i + $j] ne $rtoks[$j]) { $match = 0; last }
            }
            if ($match) { $i += scalar @rtoks; next OUTER }
        }
        return $i;
    }
    return undef;
}

sub sequence_match {
    my ($tokens, $routines) = @_;
    my $i = 0;
    my @seq;
    my @names = ('A', 'B', 'C');
    OUTER: while ($i < @$tokens) {
        for my $ri (0..$#$routines) {
            my $r = $routines->[$ri];
            my @rtoks = split /,/, $r;
            my $match = 1;
            for my $j (0..$#rtoks) {
                if ($i + $j >= @$tokens || $tokens->[$i + $j] ne $rtoks[$j]) { $match = 0; last }
            }
            if ($match) { push @seq, $names[$ri]; $i += scalar @rtoks; next OUTER }
        }
        return undef;
    }
    return join ',', @seq;
}

# space: O(grid)
# time:  O(grid * trials)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $rows = get_grid(@prog);
    my @path = trace_path($rows);
    my ($main, $A, $B, $C) = compress(@path);
    die "no routines" unless defined $main;
    $prog[0] = 2;
    my $vm = new_vm(\@prog);
    my @inp;
    for my $line ($main, $A, $B, $C, 'n') {
        push @inp, map { ord } split //, $line;
        push @inp, 10;
    }
    my $last;
    while (!$vm->{halted}) {
        my @r = step($vm, \@inp);
        if ($r[0] eq 'output') { $last = $r[1] }
        elsif ($r[0] eq 'halt') { last }
    }
    return $last;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
