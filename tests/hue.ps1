param([string]$src,[string]$dst)
Add-Type -A System.Drawing
Get-ChildItem $src -Recurse -Filter *.png | % { $m=[Drawing.Bitmap]::FromFile($_.FullName); $o=New-Object Drawing.Bitmap $m.Width,$m.Height; $g=[Drawing.Graphics]::FromImage($o)
 $cm=New-Object Drawing.Imaging.ColorMatrix; $cm.Matrix00=0;$cm.Matrix02=1;$cm.Matrix20=1;$cm.Matrix22=0; $a=New-Object Drawing.Imaging.ImageAttributes; $a.SetColorMatrix($cm)
 $g.DrawImage($m,(New-Object Drawing.Rectangle 0,0,$m.Width,$m.Height),0,0,$m.Width,$m.Height,'Pixel',$a)
 $p=Join-Path $dst $_.FullName.Substring((Resolve-Path $src).Path.Length); New-Item -ItemType Directory -Force (Split-Path $p) | Out-Null; $g.Dispose(); $m.Dispose(); $o.Save($p) }
