using System;
using System.Web.UI;
public partial class AuthErrorPage : Page
{
    protected void Page_Load(object sender,EventArgs e)
    {
        AuthSupport.DisableCache(Response); string title="\u8ba4\u8bc1\u5931\u8d25", message="\u8ba4\u8bc1\u5931\u8d25\uff0c\u8bf7\u91cd\u65b0\u767b\u5f55\u540e\u518d\u8bd5\u3002";
        switch(Request.QueryString["code"])
        {
            case "login": title="\u767b\u5f55\u5931\u8d25"; message="\u7528\u6237\u4e0d\u5b58\u5728\u6216\u5bc6\u7801\u9519\u8bef\u3002"; break;
            case "method": title="\u8bbf\u95ee\u65b9\u5f0f\u9519\u8bef"; message="\u8bf7\u4ece\u767b\u5f55\u9875\u8fdb\u5165\uff0c\u4e0d\u8981\u76f4\u63a5\u8bbf\u95ee\u6821\u9a8c\u9875\u9762\u3002"; break;
            case "session": title="\u4f1a\u8bdd\u5931\u6548"; message="\u767b\u5f55\u4f1a\u8bdd\u5df2\u5931\u6548\u3001\u5df2\u4f7f\u7528\u6216\u8ba4\u8bc1\u6d41\u7a0b\u5df2\u4e2d\u65ad\u3002"; break;
            case "post": title="\u8ba4\u8bc1\u6570\u636e\u7f3a\u5931"; message="\u672a\u6536\u5230\u5408\u6cd5\u8ba4\u8bc1\u6570\u636e\uff0c\u8bf7\u786e\u8ba4\u672c\u5730\u8ba4\u8bc1\u670d\u52a1\u662f\u5426\u6b63\u5e38\u3002"; break;
            case "authid": title="\u8ba4\u8bc1\u6570\u636e\u7f3a\u5931"; message="\u672a\u6536\u5230\u8ba4\u8bc1\u4f1a\u8bdd\u7f16\u53f7\u3002"; break;
            case "local_auth":
                title="\u672c\u5730\u52a0\u5bc6\u9501\u8c03\u7528\u5931\u8d25";
                message="\u672c\u5730\u8ba4\u8bc1\u7a0b\u5e8f\u8fd4\u56de\u4e86\u9519\u8bef\u3002"
                    + " \u9636\u6bb5\uff1a" + (Session["auth_error_stage"] as string ?? "")
                    + "\uff1b\u4ee3\u7801\uff1a" + (Session["auth_error_code"] as string ?? "")
                    + "\uff1b\u4fe1\u606f\uff1a" + (Session["auth_error_message"] as string ?? "");
                Session.Remove("auth_error_stage"); Session.Remove("auth_error_code"); Session.Remove("auth_error_message");
                break;
        }
        TitleText.Text=Server.HtmlEncode(title); Heading.Text=Server.HtmlEncode(title); Message.Text=Server.HtmlEncode(message);
    }
}
