using System;
using System.Collections;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Web;
using System.Web.Security;
using System.Web.UI;
using System.Web.UI.HtmlControls;
using System.Web.UI.WebControls;
using System.Web.UI.WebControls.WebParts;
using System.Xml.Linq;

namespace ut5_net
{
    public partial class getRandom : System.Web.UI.Page
    {
        protected void Page_Load(object sender, EventArgs e)
        {
            long dt = System.DateTime.Now.ToFileTime();
          //  Response.Write(dt+"<br/>");
            Random rd = new Random();
            int nMax = Convert.ToInt32(0x7FFFFFFF);
            int nRand = rd.Next(nMax);  //范围0 ~ +2^31 ?
            int nNext = rd.Next(1, 3);
            int nSign = nNext > 1 ? -1 : 1;
            nRand = nRand * nSign;    //扩展为 -2^31 ~ +2^31 范围

            Session["lockrand"] = nRand;
            Response.Write(Session["lockrand"]);
        }
    }
}
