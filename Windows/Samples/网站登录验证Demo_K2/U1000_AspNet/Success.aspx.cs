using System;
using System.Web.UI;
public partial class SuccessPage : Page
{
    protected void Page_Load(object sender, EventArgs e)
    {
        AuthSupport.DisableCache(Response); string token=Session["ok_token"] as string;
        if (String.IsNullOrEmpty(token) || !AuthSupport.FixedTimeEqualsHex(token,Request.QueryString["token"]??""))
        { Response.StatusCode=403; Response.TrySkipIisCustomErrors=true; Response.Write("Access Denied"); Response.End(); return; }
        Session.Remove("ok_token");
    }
}
