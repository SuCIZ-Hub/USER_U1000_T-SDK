<%@ page language="java" import="java.util.*,java.sql.*" pageEncoding="gb2312"%>
<%
String path = request.getContextPath();
String basePath = request.getScheme()+"://"+request.getServerName()+":"+request.getServerPort()+path+"/";
%>

<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">
<html>
  <head>
    <base href="<%=basePath%>">
    
    <title>My JSP 'reg.jsp' starting page</title>
    
	<meta http-equiv="pragma" content="no-cache">
	<meta http-equiv="cache-control" content="no-cache">
	<meta http-equiv="expires" content="0">    
	<meta http-equiv="keywords" content="keyword1,keyword2,keyword3">
	<meta http-equiv="description" content="This is my page">
	<!--
	<link rel="stylesheet" type="text/css" href="styles.css">
	-->

  </head>
   
<%
	String username=request.getParameter("username");
	if( null != username ){
		String password = (String)request.getParameter("password");
		Integer key1 = Integer.valueOf(request.getParameter("key1"));
		Integer key2 = Integer.valueOf(request.getParameter("key2"));
		Integer key3 = Integer.valueOf(request.getParameter("key3"));
		Integer key4 = Integer.valueOf(request.getParameter("key4"));
				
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
			
			//检查用户是否存在
			ResultSet resu = sta.executeQuery("select * from user_key where username='"+username+"'");  
			if(resu.next()){
				//用户名已注册
				out.print("<h3 style='color:#F00'>用户名已存在，请重新注册</h3>");
			}else{
				int n = sta.executeUpdate("insert into user_key values('"+username+"','"+password+"',"+key1+","+key2+","+key3+","+key4+")");
				if( n > 0 ){
					//数据库添加成功，跳转
					%>
					<jsp:forward page="index.jsp"></jsp:forward>
					<%
				}
			}
		}catch(Exception e){
            e.printStackTrace();  
		}
	}else{
		//out.print("null == username ");
	}
   %>
   <body>
	  <div>
		  <form id="form_reg" name = "form_reg" method="post">
			username<input type="text" name="username" id="username" />
			password<input type="text" name="password" id="password" /><br/>
			key1<input type="text" name="key1" id="key1" />
			key2<input type="text" name="key2" id="key2" />
			key3<input type="text" name="key3" id="key3" />
			key4<input type="text" name="key4" id="key4" /><br/>
			<input type="submit" value="注册"/>	
		  </form>
	  </div>
  </body>
</html>
