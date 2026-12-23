package com.suciz.u1000;
import java.io.IOException;import java.util.Properties;import javax.servlet.ServletException;import javax.servlet.annotation.WebServlet;import javax.servlet.http.*;
@WebServlet("/login") public final class LoginServlet extends BaseServlet{
 protected void doPost(HttpServletRequest q,HttpServletResponse r)throws IOException,ServletException{
  noCache(r);q.setCharacterEncoding("UTF-8");
  String username=trim(q.getParameter("username")),password=q.getParameter("password");
  if(username.isEmpty()||password==null||password.isEmpty()){go(q,r,"/error.jsp?code=login");return;}
  Properties cfg=AuthSupport.config();
  String dogfun=cfg.getProperty("dogfun","1"),funflag=cfg.getProperty("limit.funflag","2");
  String dynamicPassword=cfg.getProperty("limit.password","");
  if((!"1".equals(dogfun)&&!"3".equals(dogfun))||("3".equals(dogfun)&&!"1".equals(funflag)&&!"2".equals(funflag)))
   throw new ServletException("Invalid dogfun or limit.funflag in u1000.properties");
  int ran=AuthSupport.randomInt();
  Challenge c=new UserRepository(AuthSupport.databasePath(getServletContext())).authenticate(username,password,ran);
  if(c==null){go(q,r,"/error.jsp?code=login");return;}
  String id=AuthSupport.authId();
  if("1".equals(dogfun))AuthSupport.store(getServletContext(),id,c);
  String callback=cfg.getProperty("callback.url","");
  if(callback.trim().isEmpty())throw new ServletException("callback.url must be configured in u1000.properties");
  String url=cfg.getProperty("auth.service.url")+"?authid="+AuthSupport.enc(id)
   +"&ran="+AuthSupport.enc(Integer.toString(ran))+"&sn=0&dogfun="+AuthSupport.enc(dogfun)
   +"&funflag="+AuthSupport.enc(funflag)+"&password="+AuthSupport.enc(dynamicPassword)
   +"&server="+AuthSupport.enc(callback);
  r.sendRedirect(url);
 }
 private String trim(String s){return s==null?"":s.trim();}
}

