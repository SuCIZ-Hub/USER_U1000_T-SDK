package com.suciz.u1000;
import java.io.IOException;import javax.servlet.annotation.WebServlet;import javax.servlet.http.*;
@WebServlet("/lockcheck") public final class Lock32CallbackServlet extends BaseServlet{
 protected void doGet(HttpServletRequest q,HttpServletResponse r)throws IOException{go(q,r,"/error.jsp?code=method");}
 protected void doPost(HttpServletRequest q,HttpServletResponse r)throws IOException{
  noCache(r);q.setCharacterEncoding("UTF-8");
  String id=q.getParameter("authid");
  if(id==null||!id.matches("[0-9a-f]{32}")){go(q,r,"/error.jsp?code=session");return;}
  String status=q.getParameter("status");if(status==null)status="";
  if("error".equals(status)){
   Challenge failed=AuthSupport.consume(getServletContext(),id);
   if(failed==null){go(q,r,"/error.jsp?code=session");return;}
   HttpSession s=q.getSession(true);
   s.setAttribute("auth_error_stage",shortValue(q.getParameter("error_stage"),40,"local_auth"));
   s.setAttribute("auth_error_code",shortValue(q.getParameter("error_code"),80,"LOCAL_AUTH_FAILED"));
   s.setAttribute("auth_error_message",shortValue(q.getParameter("error_message"),500,"Local authentication failed"));
   go(q,r,"/error.jsp?code=local_auth");return;
  }
  if("ok".equals(status)&&"3".equals(q.getParameter("dogfun"))){
   Challenge limit=AuthSupport.consume(getServletContext(),id);
   if(limit==null){go(q,r,"/error.jsp?code=session");return;}
   String flag=q.getParameter("funflag");
   if(!"1".equals(flag)&&!"2".equals(flag)){go(q,r,"/error.jsp?code=post");return;}
   try{
    long minutes=unsigned(q.getParameter("time")),uses=unsigned(q.getParameter("count"));
    HttpSession s=q.getSession(true);
    s.setAttribute("limit_funflag",flag);s.setAttribute("limit_time",minutes);s.setAttribute("limit_count",uses);
    go(q,r,"/limit-result.jsp");return;
   }catch(NumberFormatException e){go(q,r,"/error.jsp?code=post");return;}
  }
  if(!"ok".equals(status)||!"1".equals(q.getParameter("dogfun"))){go(q,r,"/error.jsp?code=post");return;}
  int value;try{/* lock32 可能超过有符号 int 上限，先检查无符号 32 位范围再转换。 */long parsed=Long.parseLong(q.getParameter("lock32"));if(parsed<Integer.MIN_VALUE||parsed>0xffffffffL)throw new NumberFormatException("lock32 out of 32-bit range");value=(int)parsed;}
  catch(Exception e){go(q,r,"/error.jsp?code=post");return;}
  Challenge c=AuthSupport.consume(getServletContext(),id);
  if(c==null){go(q,r,"/error.jsp?code=session");return;}
  if(value==0||AuthSupport.lock32(c)!=value){go(q,r,"/error-lock.jsp");return;}
  String t=AuthSupport.token();q.getSession().setAttribute("ok_token",t);
  go(q,r,"/success.jsp?token="+AuthSupport.enc(t));
 }
 private static String shortValue(String value,int max,String fallback){
  return value==null?fallback:value.substring(0,Math.min(value.length(),max));
 }
 private static long unsigned(String value){
  if(value==null||!value.matches("[0-9]{1,10}"))throw new NumberFormatException();
  long result=Long.parseLong(value);
  if(result>4294967295L)throw new NumberFormatException();
  return result;
 }
}
