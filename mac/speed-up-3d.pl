# Replaces the 3D component packed inside Sabeltann.exe with a faster version.
# Usage: perl speed-up-3d.pl Sabeltann.exe shockwave3d.patch
use strict; use warnings; use Compress::Zlib; use Digest::SHA qw(sha256_hex);
my ($exe, $patch) = @ARGV; my ($OLD, $NEW) = ("8215fff0dfb6af952f373c524305bd8807c888693332a681b4dbecbe92db332c", "badeb297e4231282229ce353ee347b5aad6cb9b07c3e30ad6b2a142e50316819");
open my $f, "<:raw", $exe or die "$exe: $!"; local $/; my $b = <$f>; close $f;
my ($at, $len) = (0x147fe, 0xa5372);                       # where the component is stored
my $entry = index($b, "eliF" . pack("VV", $len, $at), 0x14000); die "unknown launcher\n" if $entry < 0;
my $head = substr($b, $at, 48); my $c = uncompress(substr($b, $at + 48, $len - 48));
die "unknown 3D component\n" unless defined $c && sha256_hex($c) eq $OLD;
open my $p, "<", $patch or die "$patch: $!";
for (split /\n/, <$p>) { my ($o, $h) = split; my $d = pack("H*", $h);
  $c .= "\0" x ($o + length($d) - length $c) if $o + length($d) > length $c; substr($c, $o, length $d) = $d; }
die "patch failed\n" unless sha256_hex($c) eq $NEW;
my $z = compress($c, 9); my $n = length $z;
substr($head, 4, 4) = pack "N", $n + 40; substr($head, 16, 4) = pack "N", $n + 28;
substr($head, 32, 4) = pack "N", length $c; substr($head, 40, 4) = pack "N", $n;
$b .= "\0" x (length($b) & 1); substr($b, $entry + 4, 8) = pack "VV", $n + 48, length $b;
$b .= $head . $z; $b .= "\0" x (length($b) & 1); $b .= pack "V", 0x14000;   # the end marks where the contents start
open $f, ">:raw", "$exe.new" or die $!; print $f $b; close $f or die $!; rename "$exe.new", $exe or die $!;
