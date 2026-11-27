Set-Location C:\Users\kian\Desktop\EAC\eac
& 'C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe' -z 'C:\Windows\MEMORY.DMP' -y 'srv*C:\Users\kian\AppData\Local\Temp\sym*https://msdl.microsoft.com/download/symbols' -c 'dq 0xffffdd806e63c000 L1; dq 0xffffdd806e5c0000+0x77020 L1; q' *> C:\Users\kian\Desktop\EAC\eac\dump10.txt
