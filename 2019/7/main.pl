#!/usr/bin/env perl
# https://adventofcode.com/2019/day/7
use strict;
use warnings;
use v5.34;

sub new_vm {
    my ($prog) = @_;
    return { mem => [@$prog], ip => 0, rb => 0, halted => 0 };
}

# Run VM until it needs input, produces output, or halts.
# Returns: ('output', $value) | ('input',) | ('halt',)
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
        my $m1 = int($instr / 100) % 10;
        my $m2 = int($instr / 1000) % 10;
        my $m3 = int($instr / 10000) % 10;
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
        else { die "bad op $op at $vm->{ip}" }
    }
}

sub permutations {
    my ($arr) = @_;
    return ([@$arr]) if @$arr <= 1;
    my @result;
    for my $i (0..$#$arr) {
        my @rest = (@$arr[0..$i-1], @$arr[$i+1..$#$arr]);
        for my $p (permutations(\@rest)) {
            push @result, [$arr->[$i], @$p];
        }
    }
    return @result;
}

# space: O(n)
# time:  O(120 * n)
sub p1 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $best = -1e18;
    for my $perm (permutations([0..4])) {
        my $signal = 0;
        for my $phase (@$perm) {
            my $vm = new_vm(\@prog);
            my @inputs = ($phase, $signal);
            while (1) {
                my @r = step($vm, \@inputs);
                if ($r[0] eq 'output') { $signal = $r[1]; last }
                last if $r[0] eq 'halt';
            }
        }
        $best = $signal if $signal > $best;
    }
    return $best;
}

# space: O(n)
# time:  O(120 * loops)
sub p2 {
    my ($data) = @_;
    my @prog = split /,/, $data;
    my $best = -1e18;
    for my $perm (permutations([5..9])) {
        my @vms = map { new_vm(\@prog) } 0..4;
        my @queues = map { [$perm->[$_]] } 0..4;
        push @{$queues[0]}, 0;
        my $cur = 0;
        my $last_e = 0;
        while (!$vms[4]{halted}) {
            my @r = step($vms[$cur], $queues[$cur]);
            if ($r[0] eq 'output') {
                push @{$queues[($cur + 1) % 5]}, $r[1];
                $last_e = $r[1] if $cur == 4;
            } elsif ($r[0] eq 'input') {
                $cur = ($cur + 1) % 5;
            } elsif ($r[0] eq 'halt') {
                $cur = ($cur + 1) % 5;
            }
        }
        $best = $last_e if $last_e > $best;
    }
    return $best;
}

open(my $fh, '<', 'input.txt') or die "input.txt: $!";
my $data = do { local $/; <$fh> };
$data =~ s/\s+\z//;
close $fh;

print "1: ", (p1($data) // ''), "\n";
print "2: ", (p2($data) // ''), "\n";
