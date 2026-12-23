using System;
using System.Globalization;
using System.Text.RegularExpressions;
using System.Web.UI;

public partial class LockCheckPage : Page
{
    protected void Page_Load(object sender, EventArgs e)
    {
        AuthSupport.DisableCache(Response);
        if (!String.Equals(Request.HttpMethod, "POST", StringComparison.OrdinalIgnoreCase)) { Go("Error.aspx?code=method"); return; }
        string authId = (Request.Form["authid"] ?? "").Trim();
        if (!Regex.IsMatch(authId, "^[0-9a-f]{32}$")) { Go("Error.aspx?code=session"); return; }
        string status = Request.Form["status"] ?? "";
        if (status == "error")
        {
            Challenge failed;
            if (!AuthSupport.TryConsumeChallenge(authId, out failed)) { Go("Error.aspx?code=session"); return; }
            Session["auth_error_stage"] = Short(Request.Form["error_stage"], 40, "local_auth");
            Session["auth_error_code"] = Short(Request.Form["error_code"], 80, "LOCAL_AUTH_FAILED");
            Session["auth_error_message"] = Short(Request.Form["error_message"], 500, "Local authentication failed");
            Go("Error.aspx?code=local_auth"); return;
        }
        if (status == "ok" && Request.Form["dogfun"] == "3")
        {
            string flag = (Request.Form["funflag"] ?? "").Trim();
            string time = (Request.Form["time"] ?? "").Trim();
            string count = (Request.Form["count"] ?? "").Trim();
            uint timeValue, countValue;
            Challenge limitChallenge;
            if (!AuthSupport.TryConsumeChallenge(authId, out limitChallenge)) { Go("Error.aspx?code=session"); return; }
            if ((flag != "1" && flag != "2") || !UInt32.TryParse(time, NumberStyles.None, CultureInfo.InvariantCulture, out timeValue)
                || !UInt32.TryParse(count, NumberStyles.None, CultureInfo.InvariantCulture, out countValue)) { Go("Error.aspx?code=post"); return; }
            string resultId = AuthSupport.NewAuthId();
            AuthSupport.StoreLimitResult(resultId, flag, timeValue, countValue);
            Go("LimitResult.aspx?result=" + Server.UrlEncode(resultId)); return;
        }
        if (status != "ok" || Request.Form["dogfun"] != "1") { Go("Error.aspx?code=post"); return; }
        // lock32 可能是超过 Int32.MaxValue 的无符号 32 位数，先按 Int64 解析，再按原位型校验。
        long parsedLock32;
        if (!Int64.TryParse((Request.Form["lock32"] ?? "").Trim(), NumberStyles.Integer,
            CultureInfo.InvariantCulture, out parsedLock32) || parsedLock32 < Int32.MinValue
            || parsedLock32 > UInt32.MaxValue) { Go("Error.aspx?code=post"); return; }
        int lock32 = unchecked((int)parsedLock32);
        Challenge challenge;
        if (!AuthSupport.TryConsumeChallenge(authId, out challenge)) { Go("Error.aspx?code=session"); return; }
        if (lock32 == 0 || AuthSupport.ComputeLock32(challenge) != lock32) { Go("ErrorLock.aspx"); return; }
        string token = AuthSupport.NewToken(); Session["ok_token"] = token;
        Go("Success.aspx?token=" + Server.UrlEncode(token));
    }
    private void Go(string url) { Response.Redirect(url, false); Context.ApplicationInstance.CompleteRequest(); }
    private static string Short(string value, int length, string fallback)
    { return value == null ? fallback : value.Substring(0, Math.Min(value.Length, length)); }
}
