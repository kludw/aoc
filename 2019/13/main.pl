#!/usr/bin/env perl
# https://adventofcode.com/2019/day/13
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

# space: O(screen)
# time:  O(steps)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $vm = new_vm(\@prog);
    my $blocks = 0;
    my @inp;
    my @buf;
    while (!$vm->{halted}) {
        my @r = step($vm, \@inp);
        last if $r[0] eq 'halt';
        push @buf, $r[1];
        if (@buf == 3) {
            $blocks++ if $buf[2] == 2;
            @buf = ();
        }
    }
    return $blocks;
}

# space: O(screen)
# time:  O(steps)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    $prog[0] = 2;
    my $vm = new_vm(\@prog);
    my @inp;
    my @buf;
    my ($ball_x, $paddle_x, $score) = (0, 0, 0);
    while (!$vm->{halted}) {
        my @r = step($vm, \@inp);
        if ($r[0] eq 'halt') { last }
        if ($r[0] eq 'input') {
            push @inp, ($ball_x <=> $paddle_x);
            next;
        }
        push @buf, $r[1];
        if (@buf == 3) {
            my ($x, $y, $tile) = @buf;
            if ($x == -1 && $y == 0) {
                $score = $tile;
            } else {
                if ($tile == 3) { $paddle_x = $x }
                elsif ($tile == 4) { $ball_x = $x }
            }
            @buf = ();
        }
    }
    return $score;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
