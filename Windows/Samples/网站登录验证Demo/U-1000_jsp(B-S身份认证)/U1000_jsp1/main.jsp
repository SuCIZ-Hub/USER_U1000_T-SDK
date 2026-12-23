<%@ page language="java" import="java.util.*,java.sql.*" pageEncoding="gb2312"%>
<%
String path = request.getContextPath();
String basePath = request.getScheme()+"://"+request.getServerName()+":"+request.getServerPort()+path+"/";
%>

<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    <base href="<%=basePath%>">
    
    <title>My JSP 'main.jsp' starting page</title>
    
	<meta http-equiv="pragma" content="no-cache">
	<meta http-equiv="cache-control" content="no-cache">
	<meta http-equiv="expires" content="0">    
	<meta http-equiv="keywords" content="keyword1,keyword2,keyword3">
	<meta http-equiv="description" content="This is my page">
	<!--
	<link rel="stylesheet" type="text/css" href="styles.css">
	-->

  </head>
  <jsp:useBean id="Lock" scope="application" class="com.shil" />
  
<%
	
	String username=request.getParameter("username");
  	String password=request.getParameter("password");
  	Integer ran=Integer.valueOf(session.getAttribute("ran").toString());
        Long randLock = Long.valueOf(request.getParameter("randLock32"));
        Integer randLock32=randLock.intValue();	

	try{    
		//加载驱动
        Class.forName("sun.jdbc.odbc.JdbcOdbcDriver");  
	}catch(Exception e){
            e.printStackTrace();  
	}
	
	try{
		String url="jdbc:odbc:driver={Microsoft Access Driver (*.mdb)};DBQ="+request.getRealPath("key.mdb");
		Connection conn = DriverManager.getConnection(url);
		
        Statement sta = conn.createStatement();  
        ResultSet resu = sta.executeQuery("select * from user_key where username='"+username+"' and password='"+password+"'");  
        if(resu.next()){
			Integer key1 = Integer.valueOf(resu.getString("key1"));
			Integer key2 = Integer.valueOf(resu.getString("key2"));
			Integer key3 = Integer.valueOf(resu.getString("key3"));
			Integer key4 = Integer.valueOf(resu.getString("key4"));
            
            Integer shieldpc = Lock.shiled(ran, key1, key2, key3, key4);
			out.println(shieldpc);
			out.println(randLock32);
            if(shieldpc.equals(randLock32)){
				out.println("randLock32 = shieldpc = " + String.valueOf(shieldpc) + "<br/>");
				out.println("正确");
            }else{
				out.println("randLock32 = " + String.valueOf(randLock32) + "<br/>");
				out.println("shieldpc = " + String.valueOf(shieldpc) + "<br/>");
				out.println("用户名和密码正确，加密锁错误");
            }
        }  else{
			out.println("用户名或密码错误");
		}
		
        }catch(Exception e){  
            e.printStackTrace();  
        } 
        

  	
   %>
  <body> 
    <br>
  </body>
</html>
