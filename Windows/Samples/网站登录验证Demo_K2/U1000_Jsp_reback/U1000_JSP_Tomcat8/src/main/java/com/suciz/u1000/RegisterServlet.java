package com.suciz.u1000;
import java.io.IOException;import javax.servlet.ServletException;import javax.servlet.annotation.WebServlet;import javax.servlet.http.*;
@WebServlet("/register") public final class RegisterServlet extends BaseServlet{
 protected void doPost(HttpServletRequest q,HttpServletResponse r)throws IOException,ServletException{q.setCharacterEncoding("UTF-8");String u=q.getParameter("username"),p=q.getParameter("password");int[] k=new int[4];try{if(u==null||u.trim().isEmpty()||p==null||p.isEmpty())throw new Exception();for(int i=0;i<4;i++)k[i]=Integer.parseInt(q.getParameter("key"+(i+1)));if(k[2]==0||k[3]==0)throw new Exception();}catch(Exception e){q.setAttribute("message","请完整填写合法信息，key3 和 key4 不能为 0。");q.getRequestDispatcher("/register.jsp").forward(q,r);return;}if(!new UserRepository(AuthSupport.databasePath(getServletContext())).register(u.trim(),p,k)){q.setAttribute("message","用户名已存在，请重新注册。");q.getRequestDispatcher("/register.jsp").forward(q,r);return;}go(q,r,"/index.jsp");}
}

