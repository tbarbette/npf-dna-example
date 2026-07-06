<?php
$length = isset($_GET['l']) ? (int)$_GET['l'] : 1024;
if ($length <= 0) $length = 1024;

$bases = 'ACGT';
$dna = '';
for ($i = 0; $i < $length; $i++) {
    $dna .= $bases[rand(0, 3)];
}

header('Content-Type: text/plain');
echo $dna;
