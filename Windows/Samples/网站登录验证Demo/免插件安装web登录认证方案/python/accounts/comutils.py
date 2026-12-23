import time
import os 
import ntplib 

def getNettime ():
    c = ntplib.NTPClient() 
    response = c.request('pool.ntp.org') 
    ts = response.tx_time 
    #_date = time.strftime('%Y-%m-%d', time.localtime(ts)) 
    #_time = time.strftime('%X', time.localtime(ts)) 
    #s = 'date: {} {}'.format(_date, _time)
    #print (s)
    ltime = time.mktime (time.localtime(ts))

    return ltime
