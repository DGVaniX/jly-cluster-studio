param([string]$dir,[string]$out,[int]$cols,[int]$w,[int]$h,[string]$names)
Add-Type -A System.Drawing; $f=$names -split ','; $r=[math]::Ceiling($f.Count/$cols)
$b=New-Object Drawing.Bitmap ($cols*$w),($r*$h); $g=[Drawing.Graphics]::FromImage($b); $g.InterpolationMode='HighQualityBicubic'
for($i=0;$i -lt $f.Count;$i++){ $p="$dir/$($f[$i]).png"; if(!(Test-Path $p)){continue}; $m=[Drawing.Image]::FromFile($p); $x=($i%$cols)*$w;$y=[math]::Floor($i/$cols)*$h
 $g.DrawImage($m,$x,$y,$w-6,$h-6); $g.DrawString($f[$i],(New-Object Drawing.Font 'Arial',12),[Drawing.Brushes]::Lime,$x,$y); $m.Dispose() }
$b.Save("$dir/$out")
