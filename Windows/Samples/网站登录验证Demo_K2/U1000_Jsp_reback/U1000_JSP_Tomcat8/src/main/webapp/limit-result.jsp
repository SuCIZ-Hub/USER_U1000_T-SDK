<%@ page contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" import="java.time.*,java.time.format.*" %>
<%
Object flag=session.getAttribute("limit_funflag"),time=session.getAttribute("limit_time"),count=session.getAttribute("limit_count");
if(!(flag instanceof String)||!(time instanceof Long)||!(count instanceof Long)){
 response.sendRedirect("error.jsp?code=session");return;
}
session.removeAttribute("limit_funflag");session.removeAttribute("limit_time");session.removeAttribute("limit_count");
long minutes=(Long)time,uses=(Long)count;
String timeText=minutes==4294967295L?"无限时":minutes==0?"剩余时长：0分钟":
 "到期时间："+DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss").withZone(ZoneId.of("Asia/Shanghai")).format(Instant.ofEpochSecond(minutes*60))+"（北京时间）";
%>
<!doctype html><html lang="zh-CN"><head><meta charset="UTF-8"><title>加密锁限制操作结果</title></head>
<body><h3><%="1".equals(flag)?"设置成功":"加密锁限制操作成功"%></h3>
<% if(!"1".equals(flag)){ %>操作：查询限制<br>时限：<%=timeText%><br>剩余次数：<%=uses==4294967295L?"无限次":Long.toString(uses)%><br><% } %>
<br><a href="index.jsp">返回登录页</a></body></html>
