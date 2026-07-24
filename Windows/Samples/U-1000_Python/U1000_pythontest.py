import ctypes
import random
import ctypes

# 加载动态链接库
my_dll = ctypes.WinDLL(r"./cdll8.dll")  

my_dll.WriteLockEx.restype = ctypes.c_bool
my_dll.WriteLockEx.argtypes = (ctypes.c_ulong, ctypes.c_void_p,ctypes.c_ulong,  ctypes.c_char_p, ctypes.c_ulong, ctypes.c_ulong)
my_dll.ReadLock.restype = ctypes.c_bool
my_dll.ReadLock.argtypes = (ctypes.c_ulong, ctypes.c_void_p, ctypes.c_ulong, ctypes.c_char_p, ctypes.c_ulong, ctypes.c_ulong)

def write_lockEx(uAddr, buffer, iBufLen, pszPsd, uSerial, uMini):
    # 调用C函数
    result = my_dll.WriteLockEx(uAddr, ctypes.cast(buffer, ctypes.c_void_p),iBufLen, pszPsd.encode('utf-8'), uSerial, uMini)
    return bool(result)
def read_lockEx(uAddr, buffer, iReadLen, pszPsd, uSerial, uMini):
    # 调用C函数
    result = my_dll.ReadLockEx(uAddr, ctypes.cast(buffer, ctypes.c_void_p), iReadLen, pszPsd.encode('utf-8'), uSerial, uMini)
    return bool(result)


#ShieldPC校验函数，加入用户代码中调用
def ShieldPC(nRandom, key1, key2, key3, key4):
    y, y1, y2, x1, x2, y11, y22 = 0, 0, 0, 0, 0, 0, 0
    # 保存X的高16位
    outdata2 = (nRandom & 0xffff0000) >> 16
    # 保存X的低16位
    outdata1 = nRandom & 0xffff

    x1 = outdata1
    x2 = outdata2
    y1 = x1 ^ key2
    y11 = x2 ^ key1

    y1 = (y1 + y11) % 32767
    y1 = (y1 ^ 16) % 32767
    y1 = y1 % key4
    y = (y1 ^ key3) % 50000

    y11 = (x1 + key1) % 32767
    y22 = y11 % key3
    y11 = key4 ^ x2
    y2 = (y22 ^ y11) % 50000

    y = y ^ y2
    ReTurnData = y2
    ReTurnData = ReTurnData << 16
    ReTurnData = ReTurnData ^ y

    return ReTurnData

# 定义函数签名（函数名，参数类型，返回值类型）
# 必须首先调用初始化函数“InitiateLock”，再调用其他功能函数，否者无正确返回值
my_dll.InitiateLock.restype = ctypes.c_bool
my_dll.InitiateLock.argtypes = [ctypes.c_long]

# 定义 Lock32_Function 的参数类型，包括一个长整型指针。该函数是加密锁校验算法函数
my_dll.Lock32_Function.restype = ctypes.c_bool
my_dll.Lock32_Function.argtypes = [ctypes.c_long, ctypes.POINTER(ctypes.c_long), ctypes.c_long]

my_dll.WriteLock.restype = ctypes.c_bool
my_dll.WriteLock.argtypes = (ctypes.c_ulong, ctypes.c_void_p, ctypes.c_char_p, ctypes.c_ulong, ctypes.c_ulong)
my_dll.ReadLock.restype = ctypes.c_bool
my_dll.ReadLock.argtypes = (ctypes.c_ulong, ctypes.c_void_p, ctypes.c_char_p, ctypes.c_ulong, ctypes.c_ulong)

# 创建一个长整型对象
long_value = ctypes.c_long()

# 调用 初始化函数：InitiateLock，电脑上只有一只加密锁的情况下参数传“0”即可。如果有多只的情况下，需要传递对应加密锁的SN序号
result_init = my_dll.InitiateLock(0)


# 调用 Lock32_Function 函数，并从长整型指针取回返回值与sheildpc返回值对比
nRandom = random.randint(1, 65535)
key1 = 12345
key2 = 12345
key3 = 12345
key4 = 12345
result_lock = my_dll.Lock32_Function(nRandom, ctypes.byref(long_value), 0)
result = ShieldPC(nRandom, key1, key2, key3, key4)
#ShieldPC计算值
print("ShieldPC_Result:", result)
# 加密锁返回值
print("Lock32_Result:", long_value.value)


# 写入读取调用示例
uAddr = 1
buffer = b"Hey!"
pszPsd = "abcdefgh"
uSerial = 0
uMini = 3
Readbuffer = ctypes.create_string_buffer(100)
# for i in range(200):
success=my_dll.WriteLock(uAddr, ctypes.cast(buffer, ctypes.c_void_p), pszPsd.encode('utf-8'), uSerial, uMini)
print("Write lock successful:", success)
success=my_dll.ReadLock(uAddr, ctypes.cast(Readbuffer, ctypes.c_void_p), pszPsd.encode('utf-8'), uSerial, uMini)
if success:
    data = Readbuffer.value
    print("Read lock successful, data read from buffer:", data.decode('utf-8'))
else:
    print("Read lock failed")


# 连续地址写入读取调用示例
uAddr = 411
chinese_string = "北京素志科技发展有限公司，专注数据安全方案提供！"
encoded_string = chinese_string.encode('utf-8')
buffer = ctypes.create_string_buffer(encoded_string, len(encoded_string))
WRbufLen=21
success = write_lockEx(uAddr,buffer, WRbufLen, pszPsd, uSerial, uMini)
print("Write lock successful:", success)
success = read_lockEx(uAddr, Readbuffer, WRbufLen, pszPsd, uSerial, uMini)
if success:
    data = Readbuffer.value
    print("Read lock successful, data read from buffer:", data.decode('utf-8'))
else:
    print("Read lock failed")
