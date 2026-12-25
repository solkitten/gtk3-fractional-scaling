param([ValidateSet('ruler','wxprobe')][string]$Probe='ruler', [Parameter(Mandatory=$true)][string]$Lab, [string]$GtkLibDir, [string]$ProbeDir, [string[]]$Scales=@('1.0','1.25','1.5','1.75','2.0'), [switch]$SendTestClick)
$ErrorActionPreference = 'Stop'
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class DpiRuler {
  public delegate bool EnumCallback(IntPtr hwnd,IntPtr lparam);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left,Top,Right,Bottom; }
  [StructLayout(LayoutKind.Sequential)] public struct POINT {public int X,Y;}
  [DllImport("user32.dll")] public static extern IntPtr SetThreadDpiAwarenessContext(IntPtr c);
  [DllImport("user32.dll")] public static extern bool EnumWindows(EnumCallback c,IntPtr lp);
  [DllImport("user32.dll",CharSet=CharSet.Unicode)] public static extern int GetWindowText(IntPtr hwnd,StringBuilder buf,int max);
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr hwnd,out RECT r);
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr hwnd,out RECT r);
  [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr hwnd,ref POINT p);
  [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr hwnd);
  [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr hwnd);
  [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr hwnd,uint msg,IntPtr wp,IntPtr lp);
  public static IntPtr LastWindow;
  [DllImport("dwmapi.dll")] public static extern int DwmGetWindowAttribute(IntPtr hwnd,int attr,out RECT r,int size);
  public static string Measure() {
    SetThreadDpiAwarenessContext(new IntPtr(-4));
    string result=null;
    EnumWindows(delegate(IntPtr h,IntPtr l){ var b=new StringBuilder(512); GetWindowText(h,b,b.Capacity); if(IsWindowVisible(h)&&b.ToString().Contains("GTK3 FRACTIONAL DPI RULER")){
      LastWindow=h; RECT w,c,d; POINT p=new POINT(); GetWindowRect(h,out w); GetClientRect(h,out c); ClientToScreen(h,ref p); DwmGetWindowAttribute(h,9,out d,16);
      result=String.Format("title={0} window={1}x{2} client={3}x{4} origin={5},{6} dwm={7}x{8} dpi={9}",b,w.Right-w.Left,w.Bottom-w.Top,c.Right-c.Left,c.Bottom-c.Top,p.X,p.Y,d.Right-d.Left,d.Bottom-d.Top,GetDpiForWindow(h)); return false;} return true;},IntPtr.Zero);
    return result;
  }
}
'@
Add-Type -AssemblyName System.Drawing
function Measure-Ruler { for ($i=0; $i -lt 50; $i++) {
  $r=[DpiRuler]::Measure()
  if($r){
    $r
    if($r -match 'client=(\d+)x(\d+) origin=(-?\d+),(-?\d+)'){
      $w=[int]$Matches[1];$h=[int]$Matches[2];$x=[int]$Matches[3];$y=[int]$Matches[4]
      if ($w -ge $cropWidth -and $h -ge $cropHeight) {
        $bmp=[Drawing.Bitmap]::new($cropWidth,$cropHeight); $g=[Drawing.Graphics]::FromImage($bmp)
        try {
          $g.CopyFromScreen($x,$y,0,0,$bmp.Size)
          $x0=9999;$y0=9999;$x1=-1;$y1=-1;$count=0
          for($j=0;$j -lt $bmp.Height;$j++){
            for($k=0;$k -lt $bmp.Width;$k++){
              $c=$bmp.GetPixel($k,$j)
              if(($c.R -gt 220 -and $c.B -gt 220 -and (($Probe -eq "ruler" -and $c.G -gt 220) -or ($Probe -eq "wxprobe" -and $c.G -lt 40)))){
                $count++;$x0=[Math]::Min($x0,$k);$y0=[Math]::Min($y0,$j);$x1=[Math]::Max($x1,$k);$y1=[Math]::Max($y1,$j)
              }
            }
          }
          if($count -gt 0 -and $count -lt 20000){ "color-ruler=$($x1-$x0+1)x$($y1-$y0+1) @ $x0,$y0 color-pixels=$count" } else { 'color-ruler=INVALID_CAPTURE' }
        } finally {$g.Dispose();$bmp.Dispose()}
      }
    }
    if($SendTestClick -and [DpiRuler]::LastWindow -ne [IntPtr]::Zero) { $lp=[IntPtr]($clickY*65536+60); [void][DpiRuler]::PostMessage([DpiRuler]::LastWindow,0x201,[IntPtr]1,$lp); [void][DpiRuler]::PostMessage([DpiRuler]::LastWindow,0x202,[IntPtr]0,$lp) }
    break
  }
  Start-Sleep -Milliseconds 100
}
}
if (!$GtkLibDir) { $GtkLibDir = "$Lab/build-work/gtk-prefix/lib" }
if (!$ProbeDir) { $ProbeDir = "$Lab/build-work/probes" }
$dir=Join-Path ([System.IO.Path]::GetTempPath()) 'gtk3-wslg-matrix'; New-Item -ItemType Directory -Force $dir | Out-Null
$cropWidth=250; $cropHeight=if($Probe -eq 'ruler'){110}else{420}; $clickY=if($Probe -eq 'ruler'){45}else{250}
foreach($scale in $Scales){
  $out=Join-Path $dir "${Probe}-$scale.log";$err=Join-Path $dir "${Probe}-$scale.err"
  $p=Start-Process -FilePath 'wsl.exe' -ArgumentList @('--','env','GDK_BACKEND=wayland',"GDK_FRACTIONAL_SCALE=$scale","LD_LIBRARY_PATH=$GtkLibDir","$ProbeDir/$Probe") -PassThru -WindowStyle Hidden -RedirectStandardOutput $out -RedirectStandardError $err
  "REQUEST=$scale"
  Start-Sleep -Milliseconds 500
  Measure-Ruler
  $p.WaitForExit()
  Get-Content $out
  if($p.ExitCode -ne 0){Get-Content $err;throw "Probe exit $($p.ExitCode)"}
}