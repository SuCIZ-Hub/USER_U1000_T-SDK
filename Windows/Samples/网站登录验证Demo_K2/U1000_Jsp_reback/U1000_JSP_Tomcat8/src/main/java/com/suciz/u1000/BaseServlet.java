package com.suciz.u1000;
import java.io.IOException;
import javax.servlet.http.*;
public abstract class BaseServlet extends HttpServlet {
 protected void noCache(HttpServletResponse r){r.setHeader("Cache-Control","no-store, no-cache, must-revalidate");r.setHeader("Pragma","no-cache");r.setDateHeader("Expires",0);r.setHeader("X-Content-Type-Options","nosniff");}
 protected void go(HttpServletRequest q,HttpServletResponse r,String path)throws IOException{r.sendRedirect(q.getContextPath()+path);}
}
