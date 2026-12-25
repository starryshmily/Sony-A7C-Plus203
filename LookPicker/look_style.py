from pathlib import Path
import subprocess,struct,hashlib
def restyle(b,smod,d):
 assert hashlib.sha256(b).hexdigest()=='5d17408ef273dacd4a5352ac8a7e17b1b8974351484b44c2fd21b25308b400bd'
 key='mods/LookPicker.mod'
 info=smod.validate_payload(key,b)
 old=b[108:108+68680]
 (d/'stable.bin').write_bytes(old)
 subprocess.run(['sh',d/'build_picker.sh'],check=True)
 data=(d/'picker.raw').read_bytes()
 n=0x5000
 assert len(data)==68680+n
 changed=set()
 for lo,hi in [(0xb94,0xb98),(0x4bb4,0x4bb6),(0x6f66,0x6f6a),(0x58e6,0x58ea),(0x63dc,0x63e0),(13288,13292),(13636,13640),(15096,15100),(15774,15778),(20400,20404),(0x301a,0x3024),(0x327c,0x3280),(0x5348,0x5354),(0x5e5c,0x5e6a),(0x61f8,0x6202),(0x7bf0,0x7c38)]:changed.update(range(lo,hi))
 assert all(i in changed or u==v for i,(u,v) in enumerate(zip(old,data[n:])))
 h=bytearray(b[:108]);tail=bytearray(b[108+68680:])
 struct.pack_into("<I",h,52,0x48000)
 def move(buf,i):
  val=struct.unpack_from('<I',buf,i)[0]
  struct.pack_into('<I',buf,i,val+n)
 for i in (44,56,60,100):move(h,i)
 for i in range(40,len(tail)-4,4):move(tail,i)
 # GEN_Balloon::calcAnimePos in FW 2.03, relocated with the other libObj imports.
 markers=[0x5e23c99,0x5e34e0d,0x5e350f7,0x5e34dc5,0x5e34d3f,0x5e350af,0x5e34a11,0x6313a77,0x6313eff]
 offsets=[]
 assert len(info['rlc']['libraries'])==1 and 'libObj' in info['rlc']['libraries'][0]['name']
 for v in markers:
  marker=struct.pack('<I',v)
  assert data[:n].count(marker)==1 and data.index(marker)%4==0
  offsets.append(data.index(marker))
  tail[-4:-4]=struct.pack('<I',offsets[-1])
 struct.pack_into('<H',tail,6,len(info['rlc']['relocations'])+len(markers))
 out=smod.repair_checksums(key,bytes(h)+data+bytes(tail))
 new=smod.validate_payload(key,out)
 assert [x['offset']+n for x in info['rlc']['relocations']]+offsets==[x['offset'] for x in new['rlc']['relocations']]
 return out
