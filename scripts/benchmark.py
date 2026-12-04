import argparse, subprocess
p=argparse.ArgumentParser()
p.add_argument('executables',nargs='+')
p.add_argument('--count',type=int,default=1048576)
p.add_argument('--repeat',type=int,default=3)
a=p.parse_args()
for exe in a.executables:
 for i in range(a.repeat):
  print(exe,i,subprocess.check_output([exe,'256',str(a.count)],text=True).strip())
