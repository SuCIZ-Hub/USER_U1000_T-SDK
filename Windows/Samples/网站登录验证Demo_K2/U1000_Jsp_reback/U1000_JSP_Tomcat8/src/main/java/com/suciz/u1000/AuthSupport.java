package com.suciz.u1000;

import java.io.*;
import java.net.URLEncoder;
import java.nio.ByteBuffer;
import java.nio.charset.StandardCharsets;
import java.security.*;
import java.util.*;
import javax.crypto.Mac;
import javax.crypto.spec.SecretKeySpec;
import javax.servlet.ServletContext;

public final class AuthSupport {
    private static final String CHALLENGES="authenticationChallenges";
    private AuthSupport() {}
    public static Properties config() {
        Properties p=new Properties();
        try (InputStream in=AuthSupport.class.getResourceAsStream("/u1000.properties")) { p.load(in); }
        catch (IOException | NullPointerException e) { throw new IllegalStateException("无法读取 u1000.properties", e); }
        return p;
    }
    public static String databasePath(ServletContext context) { return context.getRealPath("/WEB-INF/key.mdb"); }
    public static String token() { byte[] b=new byte[32]; new SecureRandom().nextBytes(b); return hex(b); }
    public static String authId() { byte[] b=new byte[16]; new SecureRandom().nextBytes(b); return hex(b).toLowerCase(Locale.ROOT); }
    public static int randomInt() { return new SecureRandom().nextInt(); }
    @SuppressWarnings("unchecked")
    private static Map<String,Challenge> challenges(ServletContext context) {
        synchronized (context) {
            Map<String,Challenge> m=(Map<String,Challenge>)context.getAttribute(CHALLENGES);
            if (m==null) { m=new java.util.concurrent.ConcurrentHashMap<>(); context.setAttribute(CHALLENGES,m); }
            return m;
        }
    }
    public static void store(ServletContext context,String id,Challenge c) { challenges(context).put(id,c); }
    public static Challenge consume(ServletContext context,String id) {
        if(id==null||id.trim().isEmpty()) return null;
        Challenge c=challenges(context).remove(id);
        long ttl=Long.parseLong(config().getProperty("challenge.ttl.seconds","300"))*1000L;
        return c!=null && System.currentTimeMillis()-c.createdAt<=ttl ? c:null;
    }
    private static String hex(byte[] b){StringBuilder s=new StringBuilder(b.length*2);for(byte v:b)s.append(String.format(Locale.ROOT,"%02X",v&255));return s.toString();}
    public static String enc(String s){try{return URLEncoder.encode(s,"UTF-8");}catch(UnsupportedEncodingException impossible){throw new AssertionError(impossible);}}
    public static int lock32(Challenge c) {
        int x1=c.randomValue&0xffff,x2=(c.randomValue>>>16)&0xffff;
        int y1=((x1^c.key2)+(x2^c.key1))&0xffff; if(y1>32767)y1-=32767;
        y1=(y1^16)&0xffff; if(y1>32767)y1-=32767;
        y1=(y1%c.key4)&0xffff; int y=y1^c.key3; if(y>50000)y-=50001;
        int y11=(x1+c.key1)&0xffff;if(y11>32767)y11-=32767;
        int y2=((y11%c.key3)&0xffff)^(c.key4^x2);if(y2>50000)y2-=50001;
        y^=y2; return ((y2&0xffff)<<16)^y;
    }
}
