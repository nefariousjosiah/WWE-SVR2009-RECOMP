# Draws the PlayStation button pictures (res/pad_icons/*.png) that the game shows in place of its
# Xbox ones when a PlayStation controller is in use (src/pad_icons.cpp), in the style of the
# PlayStation 3 versions' prompts (tools/pad_icons/ps3_style.ps1). All are this port's own drawings.
#
# playstation.png has the size of the game's button icon page (fontHD.pac: 256 x 512) and holds the
# drawings at the places of the Xbox buttons they stand in for; the rest is transparent, and the
# game's page keeps everything else (the D-pad, stars, WWE logo). SvR 2008 and 2009 share the page's
# layout, so this is the same picture in both (2009's loading screens' font has its own page, its
# buttons smaller in the same places: the same picture again). 2009's main menus' font has a 512 x
# 512 page of its own with the sticks with arrows besides (playstation_512.png). Others replace
# pictures of their own whole: Create-a-Superstar's RB and X buttons (64 x 64) and the controller
# picture and its silhouette (128 x 128). buttons.png has every button on its own, for the match's
# prompts.
#   powershell -ExecutionPolicy Bypass -File tools\pad_icons\make_playstation_icons.ps1
param([string]$Dir = "$PSScriptRoot\..\..\res\pad_icons")
$ErrorActionPreference = "Stop"
. "$PSScriptRoot\ps3_style.ps1"

# The places of the Xbox buttons on the game's page (x, y, width, height), from its icon glyphs.
$Cells = [ordered]@{
  Square   = @(0, 0, 64, 52);    Triangle = @(64, 0, 64, 52)
  Circle   = @(128, 0, 64, 52);  Cross    = @(192, 0, 64, 52)
  LStick   = @(0, 56, 64, 52);   RStick   = @(64, 56, 64, 52);   R3 = @(128, 56, 64, 52)
  L3       = @(66, 336, 64, 52)
  L1       = @(0, 224, 76, 52);  R1       = @(76, 224, 76, 52);  Select = @(152, 224, 96, 52)
  L2       = @(0, 280, 76, 52);  R2       = @(76, 280, 76, 52);  Start  = @(152, 280, 96, 52)
}

function DrawButtons {
  foreach ($k in "Triangle", "Circle", "Cross", "Square") { FaceButton $Cells[$k] $k 23 }
  LabelButton $Cells.LStick "L" 23; LabelButton $Cells.RStick "R" 23
  LabelButton $Cells.L3 "L3" 23; LabelButton $Cells.R3 "R3" 23
  Shoulder $Cells.L1 "L1" 62 30 20; Shoulder $Cells.R1 "R1" 62 30 20
  Shoulder $Cells.L2 "L2" 52 44 20; Shoulder $Cells.R2 "R2" 52 44 20
  NamePill $Cells.Select "SELECT" 90 32 15 0.92; NamePill $Cells.Start "START" 90 32 15 0.95
}

# A stick's top in the PS3 look (black, silver rim) with its letter, 31 x 32 around (cx, cy): laid
# over the game's stick in place of its "LS" / "RS", inside the stick, so the arrows around stay.
function StickTop([float]$cx, [float]$cy, [string]$text) {
  $w = 31; $h = 32; $x = $cx - $w / 2; $y = $cy - $h / 2
  $rect = New-Object System.Drawing.RectangleF $x, $y, $w, $h
  $path = RoundRect $x $y $w $h 9
  $g.FillPath((New-Object System.Drawing.Drawing2D.LinearGradientBrush $rect, (Color "3C3C3C"), (Color "050505"), 90), $path)
  $g.DrawPath((New-Object System.Drawing.Pen (Color "C8C8C8"), 1.4), $path)
  $gloss = New-Object System.Drawing.RectangleF ($x + $w * 0.14), ($y + $h * 0.08), ($w * 0.72), ($h * 0.42)
  $g.FillEllipse((New-Object System.Drawing.Drawing2D.LinearGradientBrush $gloss, (Color "FFFFFF" 60), (Color "FFFFFF" 0), 90), $gloss)
  Label $text $cx ($cy + 0.5) 22
}

$b = NewCanvas 256 512
DrawButtons
SaveCanvas $b "$Dir\playstation.png"

# The main menus' font's own page (fontHD.pac FNTM, 512 x 512): its left half is the page above
# again; on the right are the sticks with arrows, three columns 84 apart and six rows 76 apart (LS,
# then RS, the RS labels a pixel further right). src/pad_icons.cpp lays these over the game's.
$b = NewCanvas 512 512
DrawButtons
for ($row = 0; $row -lt 6; $row++) {
  for ($col = 0; $col -lt 3; $col++) {
    if ($row -lt 3) { $text = "L"; $cx = 304.5 } else { $text = "R"; $cx = 305.5 }
    StickTop ($cx + 84 * $col) (36 + 76 * $row) $text
  }
}
SaveCanvas $b "$Dir\playstation_512.png"

$b = NewCanvas 64 64
Shoulder @(0, 0, 64, 64) "R1" 58 32 20
SaveCanvas $b "$Dir\cas_r1.png"

$b = NewCanvas 64 64
FaceButton @(0, 0, 64, 64) "Square" 28
SaveCanvas $b "$Dir\cas_square.png"

$b = NewCanvas 128 128
DualShock3 128 128 $false
SaveCanvas $b "$Dir\controller.png"

$b = NewCanvas 128 128
DualShock3 128 128 $true
SaveCanvas $b "$Dir\controller_shadow.png"

# Every button on its own, for the game's other button pictures (src/pad_icons_tables.h, kPrompts).
ButtonSheet "$Dir\buttons.png"
