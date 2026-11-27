# Build a small data ISO containing autounattend.xml via IMAPI2 (built into
# Windows). The stream copy uses a proper C# IStream interop - the pure-
# PowerShell ADODB path doesn't work with the IMAPI result stream.
param([string]$SrcDir = "C:\Users\kian\Desktop\EAC\vm\unattend-root",
      [string]$OutIso = "C:\Users\kian\Desktop\EAC\vm\unattend.iso")

New-Item -ItemType Directory -Force -Path $SrcDir | Out-Null
Copy-Item "C:\Users\kian\Desktop\EAC\vm\autounattend.xml" "$SrcDir\autounattend.xml" -Force

Add-Type -TypeDefinition @"
using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.ComTypes;

public static class IsoWriter {
    public static void CopyComStreamToFile(object comStream, string path) {
        IStream istream = (IStream)comStream;
        byte[] buf = new byte[8192];
        IntPtr pcbRead = Marshal.AllocHGlobal(4);
        try {
            using (FileStream fs = new FileStream(path, FileMode.Create, FileAccess.Write)) {
                while (true) {
                    istream.Read(buf, buf.Length, pcbRead);
                    int read = Marshal.ReadInt32(pcbRead);
                    if (read <= 0) break;
                    fs.Write(buf, 0, read);
                }
            }
        } finally {
            Marshal.FreeHGlobal(pcbRead);
        }
    }
}
"@

$img = New-Object -ComObject IMAPI2FS.MsftFileSystemImage
$img.VolumeName = "UNATTEND"
$img.FileSystemsToCreate = 3   # ISO9660 + Joliet
$img.Root.AddTree($SrcDir, $false)
$result = $img.CreateResultImage()
[IsoWriter]::CopyComStreamToFile($result.ImageStream, $OutIso)

"ISO created: $((Get-Item $OutIso).Length) bytes"
