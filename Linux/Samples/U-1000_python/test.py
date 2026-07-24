# coding:utf-8
import os
import platform
import random
import sys
from ctypes import *




if hasattr(sys, 'frozen'):
    ROOT_PATH = os.path.dirname(os.path.abspath(sys.executable)).replace('\\', '/')  
else:
    ROOT_PATH = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')  



def get_find_lib(name):
    if platform.system() == 'Linux':
        lib_path = name + ".so"
        if os.path.isfile(lib_path):
            return os.path.abspath(lib_path)
    return None

def getDll(name):
    if name:
        _lib = get_find_lib(os.path.join(ROOT_PATH, name))
        dll = cdll.LoadLibrary(_lib)
        return dll
    return None



def getLockSn():
    p_sn = (c_ulong * 8)()
    pul_count = pointer(c_ulong(len(p_sn)))
    p_sn = pointer(p_sn)
    # dll = getDll("libtdog")
    dll = CDLL("/home/test/Desktop/test_py/libtdog.so")         #根据库的位置修改
    status = dll.GetSn(p_sn, pul_count)
    if status:
        return True
    else:
        return False


# 验证加密钥匙
class UsbLock(object):
    def __init__(self):
        # self.dll = getDll("libtdog")
        self.dll = CDLL("/home/test/Desktop/test_py/libtdog.so")     #根据库的位置修改
        if not self.dll:
            return 199
        initiate_lock = self.dll.InitiateLock(0)  
 #      if not initiate_lock:
 #      return self.dll.LYFGetLastErr()

    def shieldCheck(self, key1, key2, key3, key4):
        # random_num = int(1073741824 * (random.random()-0.5)+107374182 * random.random()-0.5)
        random_num = int(1073741824 * 0.5 + 107374182 * random.random() - 0.5)
        shield_pc_num = self.ShieldPC(random_num, key1, key2, key3, key4)
        print({"shield_pc_num":shield_pc_num})
        pu_ret = pointer(c_long(0))
        lock32_founction = self.dll.Lock32_Function(random_num, pu_ret, 0)
        print({"pu_ret":pu_ret.contents})
        if lock32_founction and pu_ret.contents.value == shield_pc_num:
            return True
        else:
            return False

    def ShieldPC(self, uRandomNum, uKey1, uKey2, uKey3, uKey4):
        # y, y1, y2, x1, x2, y11, y22 = 0
        # outdata1, outdata2 = 0
        # outdata2 = // 保存X的高16位
        outdata2 = int((uRandomNum & 0xffff0000) >> 16)
        outdata1 = int(0xffff & uRandomNum)  # 保存X的低16位
        outdata2 = 0x0000FFFF + outdata2 + 1
        x1 = outdata1
        x2 = outdata2
        x2 = x2 & 0x0000ffff

        y1 = int(x1 ^ uKey2)
        y11 = int(x2 ^ uKey1)
        y11 = y11 & 0x0000ffff

        y1 = y1 + y11
        y1 = y1 & 0x0000ffff
        if y1 > 32767:
            y1 = y1 - 32767

        y1 = int(y1 ^ 16)
        if y1 > 32767:
            y1 = y1 - 32767

        y1 = int(y1 % uKey4)
        y = int(y1 ^ uKey3)
        if y > 50000:
            y = y - 50000 - 1

        y11 = x1 + uKey1
        y11 = y11 & 0x0000ffff
        if y11 > 32767:
            y11 = y11 - 32767

        y22 = int(y11 % uKey3)
        y11 = int(uKey4 ^ x2)
        y2 = y22 ^ y11

        if y2 > 50000:
            y2 = y2 - 50000 - 1
        y = y ^ y2

        ReTurnData = y2

        ReTurnData = ReTurnData << 16  
        ReTurnData = ReTurnData ^ y

        return ReTurnData


if __name__ == '__main__':
    a = UsbLock()
    print(a.shieldCheck(12345, 12345, 12345, 12345))   #根据具体的加密锁key值修改
