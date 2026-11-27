Set-Location C:\Users\kian\Desktop\EAC\eac
& 'C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe' -z 'C:\Windows\MEMORY.DMP' -y 'srv*C:\Users\kian\AppData\Local\Temp\sym*https://msdl.microsoft.com/download/symbols' -c 'dq 0xffffed7ed4600000 L24; dq 0xffffdd806e5c0000+0x7c028 L1; q' *> C:\Users\kian\Desktop\EAC\eac\dump9.txt
