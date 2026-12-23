package com.suciz.u1000;

import java.io.Serializable;

public final class Challenge implements Serializable {
    public final int randomValue, key1, key2, key3, key4;
    public final String username;
    public final long createdAt;
    public Challenge(int randomValue, int key1, int key2, int key3, int key4, String username) {
        this.randomValue=randomValue; this.key1=key1; this.key2=key2; this.key3=key3; this.key4=key4;
        this.username=username; this.createdAt=System.currentTimeMillis();
    }
}
