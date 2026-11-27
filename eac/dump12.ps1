Set-Location C:\Users\kian\Desktop\EAC\eac
& 'C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe' -z 'C:\Windows\MEMORY.DMP' -y 'srv*C:\Users\kian\AppData\Local\Temp\sym*https://msdl.microsoft.com/download/symbols' -c 'dq 0xffffed7ed46efa08 L4; dq 0xffffed7ed4734178 L4; dq 0xffffed7ed4611dc0 L4; q' *> C:\Users\kian\Desktop\EAC\eac\dump12.txt
