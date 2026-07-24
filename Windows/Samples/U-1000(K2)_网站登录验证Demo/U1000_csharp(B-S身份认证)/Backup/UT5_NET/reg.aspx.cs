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
    public partial class reg : System.Web.UI.Page
    {
        //private String con_str = ConfigurationManager.ConnectionStrings["access_con"].ConnectionString + ConfigurationManager.ConnectionStrings["access_path"].ConnectionString;
        protected void Page_Load(object sender, EventArgs e)
        {

        }

        protected void btn_reg_Click(object sender, EventArgs e)
        {

          //  string connectionString = "Provider=Microsoft.Jet.OleDb.4.0;Data Source=~/key.mdb";
          //  string strConn = ConfigurationManager.ConnectionStrings["accessConnStr"].ConnectionString;
            String strUser = username.Text;
            String strPsd = password.Text;
            String strKey1 = key1.Text;
            String strKey2 = key2.Text;
            String strKey3 = key3.Text;
            String strKey4 = key4.Text;
            string strConn = ConfigurationManager.ConnectionStrings["access_con"].ConnectionString + "Data Source=" + Server.MapPath(ConfigurationManager.ConnectionStrings["access_path"].ConnectionString);

            using(OleDbConnection objConn = new OleDbConnection(strConn))
            {
                objConn.Open();

                using (OleDbCommand objComm = objConn.CreateCommand())
                {
                    String strCmd;
                    strCmd = "select * from user_key where username=@UN";
                    objComm.Parameters.Add(new OleDbParameter("UN", username.Text));            //参数化查询
                    objComm.CommandText = strCmd;
                    using (OleDbDataReader Reader = objComm.ExecuteReader())
                    {
                        if (Reader.Read())               //如果找到
                        {
                            //用户已存在
                            Response.Write("用户名已存在，<a href=\"javascript:history.back()\">返回</a>重新注册");
                            Response.End();
                        }
                    }
                }

                using(OleDbCommand objComm = objConn.CreateCommand())
                {
                  //  String strCmd = "insert into user_key values('" + strUser + "','" + strPsd + "','" + strKey1 + "','" + strKey2 + "','" + strKey3 + "','" + strKey4 + "')";
                    String strCmd = "insert into user_key values(@USER,@PSD,@KEY1,@KEY2,@KEY3,@KEY4)";
                    objComm.Parameters.Add(new OleDbParameter("USER", strUser));
                    objComm.Parameters.Add(new OleDbParameter("PSD", strPsd));
                    objComm.Parameters.Add(new OleDbParameter("KEY1", strKey1));
                    objComm.Parameters.Add(new OleDbParameter("KEY2", strKey2));
                    objComm.Parameters.Add(new OleDbParameter("KEY3", strKey3));
                    objComm.Parameters.Add(new OleDbParameter("KEY4", strKey4));
                    objComm.CommandText = strCmd; 
                    try
                    {
                        int n = objComm.ExecuteNonQuery();
                        if (n > 0)
                        {
                            Response.Write("注册成功<br/>");
                            Response.Redirect("Default.aspx");
                        }
                        else
                        {
                            Response.Write("注册失败<br/>");
                        }
                    }
                    catch (System.Exception ex)
                    {
                        Response.Write(ex.Message);
                    }
                }
            }

        }
    }
}
