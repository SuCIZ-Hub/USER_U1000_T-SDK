<%@ page contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%! private String esc(Object value) {
 String s=value==null?"":value.toString();
 return s.replace("&","&amp;").replace("<","&lt;").replace(">","&gt;").replace("\"","&quot;").replace("'","&#39;");
} %>
<%
String code=request.getParameter("code"),title="认证失败",msg="认证失败，请重新登录后再试。";
if("login".equals(code)){title="登录失败";msg="用户不存在或密码错误。";}
else if("method".equals(code)){title="访问方式错误";msg="请从登录页面重新进入。";}
else if("session".equals(code)){title="会话失效";msg="登录会话已失效或认证流程已中断，请重新登录。";}
else if("post".equals(code)){title="认证数据缺失";msg="未收到合法认证数据，请确认本地认证服务是否正常。";}
else if("authid".equals(code)){title="认证数据缺失";msg="未收到认证会话编号。";}
else if("local_auth".equals(code)){title="本地加密锁调用失败";msg="本地认证程序返回了错误。";}
Object stage=null,errorCode=null,errorMessage=null;
if("local_auth".equals(code)){
 stage=session.getAttribute("auth_error_stage");errorCode=session.getAttribute("auth_error_code");
 errorMessage=session.getAttribute("auth_error_message");
 session.removeAttribute("auth_error_stage");session.removeAttribute("auth_error_code");
 session.removeAttribute("auth_error_message");
}
%>
<!doctype html><html lang="zh-CN"><head><meta charset="UTF-8"><title><%=esc(title)%></title></head>
<body><h3><%=esc(title)%></h3><%=esc(msg)%><br>
<% if(stage!=null){ %>错误阶段：<%=esc(stage)%><br>错误代码：<%=esc(errorCode)%><br>错误信息：<%=esc(errorMessage)%><br><% } %>
<br><a href="index.jsp">返回登录页</a></body></html>
