package com.suciz.u1000;

import com.healthmarketscience.jackcess.*;
import java.io.File;
import java.io.IOException;
import java.util.*;

public final class UserRepository {
    private final File file;
    public UserRepository(String path){if(path==null)throw new IllegalStateException("应用必须以解压目录部署，无法定位 key.mdb");file=new File(path);}
    public Challenge authenticate(String username,String password,int random) throws IOException {
        try(Database db=DatabaseBuilder.open(file)){Table t=db.getTable("user_key"); List<? extends Column> c=t.getColumns();
            for(Row r:t){if(Objects.equals(username,text(r,c,0))&&Objects.equals(password,text(r,c,1)))return new Challenge(random,num(r,c,2),num(r,c,3),num(r,c,4),num(r,c,5),username);}
        } return null;
    }
    public boolean register(String username,String password,int... keys)throws IOException{
        try(Database db=DatabaseBuilder.open(file)){Table t=db.getTable("user_key");List<? extends Column> c=t.getColumns();for(Row r:t)if(Objects.equals(username,text(r,c,0)))return false;
            t.addRow(username,password,keys[0],keys[1],keys[2],keys[3]);return true;}
    }
    private static Object value(Row r,List<? extends Column> c,int i){return r.get(c.get(i).getName());}
    private static String text(Row r,List<? extends Column> c,int i){Object v=value(r,c,i);return v==null?null:v.toString();}
    private static int num(Row r,List<? extends Column> c,int i){return ((Number)value(r,c,i)).intValue();}
}
