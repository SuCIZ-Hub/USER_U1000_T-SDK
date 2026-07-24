<%@LANGUAGE="VBSCRIPT" CODEPAGE="936"%>
<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd">
<html xmlns="http://www.w3.org/1999/xhtml">
<head>
<meta http-equiv="Content-Type" content="text/html; charset=gb2312" />
<title>无标题文档</title>
</head>
<%
	'注册信息
	dim userrname,password,key1,key2,key3,key4

	username=request.Form("username")
	password=request.Form("password")
	key1=Request.Form("key1")
	key2=Request.Form("key2")
	key3=Request.Form("key3")
	key4=Request.Form("key4")
	'这里应当对参数做合法性判断
	

	'链接数据库，把用户名、密码和对应加密锁的key值录入到数据库中，以备登陆验证时使用
	Dim conn 
	Dim dbPath
	set conn = Server.CreateObject("ADODB.connection")
	
	'需要启用父目录功能，key.mdb需要有everyone或者IIS帐户的完全控制权限
	dbPath = Server.MapPath("../key.mdb")

	'数据库连接
	conn.ConnectionString = "provider=microsoft.jet.oledb.4.0;"
    conn.Open dbPath
	'检查用户名是否已存在
	set rs = conn.execute("select * from user_key where username='"+username+"'",1,1)
	if not rs.eof then
		response.write("用户名已存在，<a href=""javascript:history.back()"">返回</a>重新注册")

		'关闭数据库
		conn.close
		set conn=nothing

	else
		response.write "不存在的用户名"
		'用户名不存在，可以注册


		'更新数据库
		conn.execute("insert into user_key values('"+username+"','"+password+"',"+key1+","+key2+","+key3+","+key4+")")
		
		'关闭数据库
		conn.close
		set conn=nothing

		'注册成功，重定向至登录页面
		response.Redirect("../default.asp")
	end if
	
	
%>
<body>
</body>
</html>
