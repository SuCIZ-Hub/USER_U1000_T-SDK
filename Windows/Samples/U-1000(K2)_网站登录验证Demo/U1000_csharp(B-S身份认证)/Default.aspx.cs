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
using System.Data.OleDb;

namespace ut5_net
{
    public partial class Default : System.Web.UI.Page
    {
        protected void Page_Load(object sender, EventArgs e)
        {
          
        }

        protected void btn_login_Click(object sender, EventArgs e)
        {
            Int32 lockrand = Convert.ToInt32(Session["lockrand"]);
            String randLock32 = Request.Form["randlock32"].ToString();

            //Response.Write(lockrand);
            //Response.Write(randLock32);

            string strConn = ConfigurationManager.ConnectionStrings["access_con"].ConnectionString + "Data Source=" + Server.MapPath(ConfigurationManager.ConnectionStrings["access_path"].ConnectionString);

            using (OleDbConnection objConn = new OleDbConnection(strConn))
            {
                objConn.Open();
                
                using (OleDbCommand objComm = objConn.CreateCommand())
                {
                    String strCmd;
                    /*显示当前所有数据
                    strCmd = "select * from user_key";

                    objComm.CommandText = strCmd;

                    using(OleDbDataReader Reader=objComm.ExecuteReader())
                    {
                        while(Reader.Read())
                        {
                            String strUsername = Reader.GetString(Reader.GetOrdinal("username"));
                            String strPassword = Reader.GetString(Reader.GetOrdinal("password"));
                            int iKey1 = Reader.GetInt32(Reader.GetOrdinal("key1"));
                            int iKey2 = Reader.GetInt32(Reader.GetOrdinal("key2"));
                            int iKey3 = Reader.GetInt32(Reader.GetOrdinal("key3"));
                            int iKey4 = Reader.GetInt32(Reader.GetOrdinal("key4"));
                            Response.Write(strUsername + " " + strPassword + " " + iKey1 + " " + iKey2 + " " + iKey3 + " " + iKey4 + "<br/>");
                        }
                    }
                    */
                    strCmd = "select * from user_key where username=@UN and password=@P";
                    objComm.Parameters.Add(new OleDbParameter("UN", username.Text));            //参数化查询
                    objComm.Parameters.Add(new OleDbParameter("P", password.Text));
                    objComm.CommandText = strCmd;

                    using (OleDbDataReader Reader = objComm.ExecuteReader())
                    {
                        if(Reader.Read())               //如果找到
                        {
                            int iKey1 = Reader.GetInt32(Reader.GetOrdinal("key1"));
                            int iKey2 = Reader.GetInt32(Reader.GetOrdinal("key2"));
                            int iKey3 = Reader.GetInt32(Reader.GetOrdinal("key3"));
                            int iKey4 = Reader.GetInt32(Reader.GetOrdinal("key4"));


                            Int32 ret = Tdog.shieldPC(lockrand, 
                                Convert.ToUInt16(iKey1), 
                                Convert.ToUInt16(iKey2), 
                                Convert.ToUInt16(iKey3), 
                                Convert.ToUInt16(iKey4));

                            if ( ret == Convert.ToInt32(randLock32))
                            {
                                Response.Redirect("ok.html");
                            }
                            else
                            {
                                Response.Redirect("error.html");
                            }
                        }else{
                            //没找到用户名
                            Response.Write("用户名或密码不正确");
                            Response.Redirect("error.html");
                        }
                    }
                }
            }
        }
    }
}
