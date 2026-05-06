#!/usr/bin/env perl
# https://adventofcode.com/2019/day/23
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
        else { die }
    }
}

sub run_network {
    my ($prog, $part2) = @_;
    my @vms = map { new_vm($prog) } 0..49;
    my @queues = map { [$_] } 0..49;
    my @send_buf = map { [] } 0..49;
    my $nat = [undef, undef];
    my $last_nat_y;
    while (1) {
        my $any_activity = 0;
        for my $i (0..49) {
            my $vm = $vms[$i];
            my @r = step($vm, $queues[$i]);
            if ($r[0] eq 'output') {
                $any_activity = 1;
                push @{$send_buf[$i]}, $r[1];
                if (@{$send_buf[$i]} == 3) {
                    my ($addr, $x, $y) = @{$send_buf[$i]};
                    $send_buf[$i] = [];
                    if ($addr == 255) {
                        if (!$part2) { return $y }
                        $nat = [$x, $y];
                    } else {
                        push @{$queues[$addr]}, $x, $y;
                    }
                }
            } elsif ($r[0] eq 'input') {
                if (!@{$queues[$i]}) {
                    push @{$queues[$i]}, -1;
                } else {
                    $any_activity = 1;
                }
            }
        }
        if (!$any_activity && $part2 && defined $nat->[0]) {
            my $allEmpty = 1;
            for my $q (@queues) {
                if (@$q && !(scalar(@$q) == 1 && $q->[0] == -1)) { $allEmpty = 0; last }
            }
            if ($allEmpty) {
                push @{$queues[0]}, $nat->[0], $nat->[1];
                if (defined $last_nat_y && $last_nat_y == $nat->[1]) {
                    return $nat->[1];
                }
                $last_nat_y = $nat->[1];
            }
        }
    }
}

# space: O(50 * prog)
# time:  O(network steps)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    return run_network(\@prog, 0);
}

# space: O(50 * prog)
# time:  O(network steps)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    return run_network(\@prog, 1);
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
