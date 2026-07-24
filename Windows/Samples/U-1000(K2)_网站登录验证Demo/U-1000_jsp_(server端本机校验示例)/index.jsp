<%@ page language="java" import="java.util.*,java.lang.*,DLL.*" pageEncoding="gb2312"%>

<html>
	<head><title>JSP Server Key</title></head>
	<body>

	<!--DLL.UT_DLL 加密锁类 -->
	<jsp:useBean id="ut" class="DLL.UT_DLL">
	</jsp:useBean>
	
	<!--DLL.Tdog 上位机进行ShieldPC的类; -->
	<jsp:useBean id="dog" class="DLL.Tdog">
	</jsp:useBean>
	
	<%
		//产生随机数; -2^31 ~ +2^31
		Integer rand= dog.getRand();
		
		//下位机调用shieldPC算法
		//ret 保存下位机对随机数运算后的结果
		int ret[] = new int[1];
		
		//获取函数返回值;,成功为true,失败为false;
		boolean bRet = false;
		//操作加密锁，初始化加密锁
		bRet = ut.InitiateLock(0);
		out.println("ut.InitiateLock(0) = ");
		out.println(bRet);
		out.println("<br/>");

		//初始化成功后去操作加密锁
		if( bRet )
		{
			//调用Lock32_Function()返回，加密锁对random运算后的结果;
			bRet = ut.Lock32_Function(rand, ret, 0);
			
			out.println("Lock32_Function = ret ");
			out.println(ret[0]);
			out.println("<br/>");
		
		
			//调用完毕后需要调用终止调用函数,该函数总是成功
			bRet = ut.TerminateLock(0);
			out.println("TerminateLock =");
			out.println(bRet);
			out.println("<br/>");
		}else
		{
			out.println("初始化失败:");
			long errorcode = ut.LYFGetLastErr();
			out.println(errorcode);
			out.println("<br/>");
		}
		
		//上位机调用shieldPC算法
		int key1 = 12345;
		int key2 = 12345;
		int key3 = 12345;
		int key4 = 12345;
		int nRet = 0;
		nRet = dog.ShieldPC(rand, key1, key2, key3, key4);
		out.println("ShieldPC=");
		out.println(nRet);
		out.println("<br/>");
		
		
		//比较上位机和下位算法的运算结果
		if( nRet == ret[0] )
		{
			//对于同一个随机数，当ShieldPC与Lock32_Function的结果相同时，说明加密锁正常，否则加密锁期限设置到期
			out.println("Lock32_Function成功，网页可访问");
		}else{
			out.println("Lock32_Function失败，禁止访问");
		}
	%>
	</body>
</html>
