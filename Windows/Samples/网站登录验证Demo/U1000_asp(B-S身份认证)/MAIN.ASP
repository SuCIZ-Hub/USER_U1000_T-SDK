<%@LANGUAGE="VBSCRIPT" CODEPAGE="936"%>
<!-- #include file = "ShieldPC.asp" -->
<%
	'取出会话中存储的随机数
	lockrand=Session("lockrand")
	dim key1,key2,key3,key4
	
	'获得客户端传递的用户名、密码和加密锁返回值
	username=Request("username")
	password=Request("password")
	randLock32=Request("randlock32")
	
	'链接数据库
	dim connstr,db
	db = "key.mdb"
	connstr="DRIVER={Microsoft Access Driver (*.mdb)};PWD=;DBQ=" & server.mappath(db)
	set conn=server.createobject("ADODB.CONNECTION")
	conn.open connstr
	
	'通过用户名、密码检索出相应用户记录，取出用户记录中的4组key值
	set rs = conn.execute("select * from user_key where username='"+username+"' and password='"+password+"'",1,1)
	if not rs.eof then
		key1=rs("key1")
		key2=rs("key2")
		key3=rs("key3")
		key4=rs("key4")
	
		'以会话中取出的随机数、加密锁的4组key值做参数，调用加密锁服务器端校验接口shieldpc（），获得服务器端校验数据
		randShield=shieldpc(lockrand,key1,key2,key3,key4)
		'判断客户端加密锁返回值和服务器端校验数据值是否相等，判断用户登录身份是否合法

		if Cstr(randShield)=Cstr(randLock32) Then
			'合法
			response.Redirect("ok.asp")
			response.End()
		Else
			' response.write "random = " & lockrand & "<br/>"
			' response.write "randShield = " & randShield & "<br/>"
			' response.write "randLock32 = " & randLock32 & "<br/>"
			'用户名、密码正确，加密锁不合法
			response.Redirect("error.asp")
			response.End()
		end if
	Else
	
		'用户名、密码不正确
		response.Redirect("error1.asp")
		response.End()
	end if
%>
</html>
