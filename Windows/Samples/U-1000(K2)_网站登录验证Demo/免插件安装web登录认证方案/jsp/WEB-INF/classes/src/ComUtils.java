package com;

import java.net.*;

public class ComUtils {
    public ComUtils () {
    }

    public long getNetTime () {
        try {
            URL url = new URL("http://www.baidu.com/");
            URLConnection uc = url.openConnection();
            uc.connect();

            long id = uc.getDate() / 1000;

            return id;
        }
        catch (Exception e) {
        }

        return 0;
    }

    public static void main(String[] args){
    }
}