
def shieldPC( uRandomNum,  uKey1,  uKey2,  uKey3,  uKey4):

    outdata2 = int((uRandomNum & 0xffff0000) >> 16)
    outdata1 = int(uRandomNum & 0x0000ffff)

    x1 = outdata1
    x2 = outdata2

    y1 = (x1 ^ uKey2)
    y11 = (x2 ^ uKey1)
    y1 &= 0xffff
    y11 &= 0xffff

    y1 = (y1 + y11)
    y1 &= 0xffff
    if (y1 > 32767):
        y1 = (y1 - 32767)
        y1 &= 0xffff
    y1 = (y1 ^ 16)
    y1 &= 0xffff
    if (y1 > 32767):
        y1 = (y1 - 32767)
        y1 &= 0xffff

    y1 = (y1 % uKey4)
    y1 &= 0xffff
    y = (y1 ^ uKey3)
    y &= 0xffff
    if (y > 50000):
        y = (y - 50000 - 1)
        y &= 0xffff

    y11 = (x1 + uKey1)
    y11 &= 0xffff
    if (y11 > 32767):
        y11 = (y11 - 32767)
        y11 &= 0xffff

    y22 = (y11 % uKey3)
    y22 &= 0xffff
    y11 = (x2 ^ uKey4)
    y11 &= 0xffff
    y2 = (y22 ^ y11)
    y2 &= 0xffff

    if (y2 > 50000):
        y2 = (y2 - 50000 - 1)
        y2 &= 0xffff

    y = (y ^ y2)
    y &= 0xffff

    ReturnData = y2
    if (ReturnData << 16)&0x80000000 != 0x80000000:
        ReturnData = (ReturnData << 16)
    else:
        ReturnData = (ReturnData << 16) | (~0xFFFFFFFF)

    ReturnData = ReturnData ^ y
    return ReturnData