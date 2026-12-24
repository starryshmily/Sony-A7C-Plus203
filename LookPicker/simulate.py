from pathlib import Path
import runpy
import sys

def session():
 ns=runpy.run_path(str(Path(__file__).with_name("sim.py")))
 keys,run,B,sym=[ns[k] for k in ("keys","run","B","sym")]
 def action(name):
  if name=="open":run(B+sym["opened"])
  elif name=="close":
   run(ns["core"]+0x63dc,stop=ns["core"]+0x63e0)
   # Base panels are destroyed separately, after the extension's cleanup.
   assert not ns['get'](0xac00)
   for i in range(17,1,-1):
    assert ns['parents'].pop(ns['s']+0x1638+512*i)==ns['s']+0x1638
   assert not ns['parents']
  else:raise AssertionError
 return action,keys,ns

if __name__=="__main__":
 if not __debug__ or len(sys.argv)!=2:sys.exit("python3 simulate.py /path/to/FW203/libObj.so")
 for test in sorted(Path(__file__).parent.glob("test_*.py")):
  runpy.run_path(str(test))
