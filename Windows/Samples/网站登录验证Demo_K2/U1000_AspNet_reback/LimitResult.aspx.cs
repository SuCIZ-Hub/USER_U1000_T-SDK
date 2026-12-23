using System;
using System.Globalization;
using System.Web.UI;

public partial class LimitResultPage : Page
{
    protected void Page_Load(object sender, EventArgs e)
    {
        AuthSupport.DisableCache(Response);
        TitleText.Text = "\u52a0\u5bc6\u9501\u9650\u5236\u64cd\u4f5c\u7ed3\u679c";
        LimitOperationResult result;
        if (!AuthSupport.TryConsumeLimitResult(Request.QueryString["result"], out result))
        { Response.Redirect("Error.aspx?code=session", true); return; }
        string flag = result.FunFlag;
        uint time = result.Time, count = result.Count;
Heading.Text = flag == "1" ? "\u8bbe\u7f6e\u6210\u529f" : "\u52a0\u5bc6\u9501\u9650\u5236\u64cd\u4f5c\u6210\u529f";
        if (flag == "1") return;
string timeText = time == UInt32.MaxValue ? "\u65e0\u9650\u65f6" : time == 0 ? "\u5269\u4f59\u65f6\u957f\uff1a0\u5206\u949f"
            : "\u5230\u671f\u65f6\u95f4\uff1a" + TimeZoneInfo.ConvertTimeFromUtc(
                new DateTime(1970, 1, 1, 0, 0, 0, DateTimeKind.Utc).AddMinutes(time),
                TimeZoneInfo.FindSystemTimeZoneById("China Standard Time"))
                .ToString("yyyy-MM-dd HH:mm:ss", CultureInfo.InvariantCulture);
Details.Text = "\u64cd\u4f5c\uff1a\u67e5\u8be2\u9650\u5236<br />\u65f6\u9650\uff1a" + Server.HtmlEncode(timeText)
+ "<br />\u5269\u4f59\u6b21\u6570\uff1a" + (count == UInt32.MaxValue ? "\u65e0\u9650\u6b21" : count.ToString(CultureInfo.InvariantCulture));
    }
}
