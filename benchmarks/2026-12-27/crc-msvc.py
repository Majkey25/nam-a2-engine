import ctypes, pathlib, re, struct, random, zlib
p=pathlib.Path(__file__).parent
header=(p/'namb/namb_reader.h').read_text(encoding="utf-8")
errors=re.findall(r'^\s*(NAMB_(?:OK|ERR_\w+))\s*(?:=\s*0)?\s*,?',header,re.MULTILINE)
assert errors[0]=='NAMB_OK' and len(errors)==len(set(errors)),errors
fn=ctypes.CDLL(str(p/'verify.dll')).namb_verify_crc
fn.argtypes=ctypes.c_void_p,ctypes.c_size_t
fn.restype=ctypes.c_int
def check(b, length, name):
    buf=(ctypes.c_char * len(b)).from_buffer(b)
    code=fn(ctypes.byref(buf,1),length)
    assert code==errors.index(name),(code,name,length)
assert fn(None,32)==errors.index('NAMB_ERR_SIZE')
b=bytearray(34)
for n in range(32):
    check(b,n,"NAMB_ERR_SIZE")
    struct.pack_into('<I',b,9,n)
    check(b,32,"NAMB_ERR_TRUNCATED")
rng=random.Random(310)
sizes=[*range(32,1025),2047,2048,2049,7980,49080]
for n in sizes:
    b=bytearray(rng.randbytes(n+9))
    struct.pack_into('<I',b,9,n)
    struct.pack_into('<I',b,25,zlib.crc32(b[1:25]+b[29:n+1]))
    check(b,n,'NAMB_OK')
    check(b,n+8,'NAMB_OK')
    check(b,n-1,'NAMB_ERR_SIZE' if n==32 else 'NAMB_ERR_TRUNCATED')
    for pos in (0,23,24,27,28,n-1):
        b[pos+1]^=1
        check(b,n,'NAMB_ERR_CRC')
        b[pos+1]^=1
print(f'PASS {len(sizes)} lengths, {6*len(sizes)} changes, all 32 short lengths and invalid declared sizes, null, unaligned buffers and trailing data.')
