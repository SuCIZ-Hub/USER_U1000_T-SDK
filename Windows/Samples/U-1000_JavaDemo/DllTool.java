package com.jds.tools.license;

import DLL.UT_DLL;

public class DllTool {

	public static void main(String[] args)
	{
		long serial = 0;
		long mini = 0;
		byte[] password = "abcdefgh".getBytes();
		
		long addr = 1;
		
		String sIn = "世界你好，世界再见;" 
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		+ "世界你好，世界再见;"
		;
		
		
		
		UT_DLL dll = new UT_DLL();

		boolean result = dll.InitiateLock(0);
		if (!result){
			String msg = "授权令牌初始化失败";
			System.out.println(msg);
		}
		
		byte[] in = sIn.getBytes();
		int inLen = in.length;

		System.out.println("in.length = " + inLen);
		
		result = dll.WriteLockEx(addr, in, inLen, password, serial, mini);
		if( !result){
			String msg = "WriteLockEx, 获取令牌信息出错，错误码：" + Long.toHexString(dll.LYFGetLastErr());
			System.out.println(msg);
		}else{
			System.out.print("WriteLockEx Success:");
			System.out.println(sIn);
		}
		
		int outLen = inLen;
		byte[] out = new byte[outLen];
		
		result = dll.ReadLockEx(addr, out, outLen, password, serial, mini);
		if (!result){
			String msg = "ReadLockEx, 获取令牌信息出错，错误码：" + Long.toHexString(dll.LYFGetLastErr());
			System.out.println(msg);
		}else{
			String sOut = new String(out);
			System.out.print("ReadLockEx Success:");
			System.out.println(sOut);
		}
		
		dll.TerminateLock(0);
	}
}
