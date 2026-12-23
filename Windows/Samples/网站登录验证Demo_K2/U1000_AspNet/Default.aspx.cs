using System;
using System.Configuration;
using System.Data.OleDb;
using System.Globalization;
using System.Web.UI;

public partial class LoginPage : Page
{
    protected void Page_Load(object sender, EventArgs e) { AuthSupport.DisableCache(Response); }

    protected void LoginButton_Click(object sender, EventArgs e)
    {
        string username = Username.Text.Trim(), password = LoginPassword.Text;
        if (username.Length == 0 || password.Length == 0) { Message.Text = "\u7528\u6237\u540d\u548c\u5bc6\u7801\u4e0d\u80fd\u4e3a\u7a7a\u3002"; return; }
        Challenge challenge;
        using (OleDbConnection connection = AuthSupport.OpenDatabase())
        using (var command = new OleDbCommand("SELECT * FROM user_key WHERE [username]=? AND [password]=?", connection))
        {
            command.Parameters.Add("@username", OleDbType.VarWChar, 255).Value = username;
            command.Parameters.Add("@password", OleDbType.VarWChar, 255).Value = password;
            using (OleDbDataReader reader = command.ExecuteReader())
            {
                if (!reader.Read()) { Response.Redirect("Error.aspx?code=login", true); return; }
                challenge = new Challenge { RandomValue=AuthSupport.NewRandomInt32(), Key1=Convert.ToInt32(reader[2]),
                    Key2=Convert.ToInt32(reader[3]), Key3=Convert.ToInt32(reader[4]), Key4=Convert.ToInt32(reader[5]),
                    Username=username, CreatedUtc=DateTime.UtcNow };
            }
        }
        string authId = AuthSupport.NewAuthId(); AuthSupport.StoreChallenge(authId, challenge);
        AuthSupport.EnsureCrossSiteSessionCookie();
        string service = ConfigurationManager.AppSettings["AuthServiceUrl"];
        string callback = ConfigurationManager.AppSettings["LockCheckCallbackUrl"];
        if (String.IsNullOrWhiteSpace(callback))
            throw new ConfigurationErrorsException("LockCheckCallbackUrl must be configured in Web.config.");
        string dogFun = ConfigurationManager.AppSettings["DogFun"] ?? "1";
        string funFlag = ConfigurationManager.AppSettings["LimitFunFlag"] ?? "2";
        string dynamicPassword = ConfigurationManager.AppSettings["DynamicPassword"] ?? "";
        if ((dogFun != "1" && dogFun != "3") || (dogFun == "3" && funFlag != "1" && funFlag != "2"))
            throw new ConfigurationErrorsException("Invalid DogFun or LimitFunFlag in Web.config.");
        // auth.html displays SetLimit locally and does not POST to the callback.
        if (dogFun == "3") { Challenge unused; AuthSupport.TryConsumeChallenge(authId, out unused); }
        string url = service + "?authid=" + Server.UrlEncode(authId) + "&ran=" + Server.UrlEncode(challenge.RandomValue.ToString(CultureInfo.InvariantCulture))
            + "&sn=0&dogfun=" + Server.UrlEncode(dogFun)
            + "&funflag=" + Server.UrlEncode(funFlag) + "&password=" + Server.UrlEncode(dynamicPassword)
            + "&server=" + Server.UrlEncode(callback);
        Response.Redirect(url, true);
    }
}
