param($d)
Add-Type -A System.Drawing
function New-Pic($w,$h,$bg,$name,$draw){ $b=New-Object Drawing.Bitmap $w,$h; $g=[Drawing.Graphics]::FromImage($b); $g.SmoothingMode='AntiAlias'; $g.Clear($bg); & $draw $g; $g.Dispose(); $b.Save("$d/$name"); $b.Dispose() }
$T=[Drawing.Color]::Transparent
$side={ param($g) $g.FillRectangle([Drawing.Brushes]::LimeGreen,150,200,900,200); $g.FillRectangle([Drawing.Brushes]::LimeGreen,350,100,450,120); $g.FillEllipse([Drawing.Brushes]::DimGray,250,330,140,140); $g.FillEllipse([Drawing.Brushes]::DimGray,800,330,140,140) }
New-Pic 1200 600 $T 'car.png' $side
New-Pic 1200 600 ([Drawing.Color]::White) 'car_white.png' $side
$top={ param($g) $g.FillRectangle([Drawing.Brushes]::DeepSkyBlue,200,60,200,480); $g.FillRectangle([Drawing.Brushes]::Navy,220,200,160,180) }
New-Pic 600 600 $T 'door_base.png' $top
New-Pic 600 600 $T 'door_lf.png' { param($g) $g.FillRectangle([Drawing.Brushes]::Red,110,200,90,30) }
New-Pic 600 600 $T 'door_rf_whole.png' { param($g) & $top $g; $g.FillRectangle([Drawing.Brushes]::Yellow,400,200,90,30) }
New-Pic 600 300 $T 'door_wrong.png' $top
