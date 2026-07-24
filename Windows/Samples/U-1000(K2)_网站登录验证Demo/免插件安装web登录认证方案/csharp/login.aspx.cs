using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Web.UI;
using System.Web.UI.WebControls;
using System.Configuration;
using System.Data.OleDb;

public partial class login : System.Web.UI.Page
{
    protected void Page_Load (object sender, EventArgs e)
    {
        string type = Request.Form["type"];
        if (type != null && type.Equals ("login"))
        {
            string strConn = ConfigurationManager.ConnectionStrings["access_con"].ConnectionString + "Data Source=" + Server.MapPath (ConfigurationManager.ConnectionStrings["access_path"].ConnectionString);
            using (OleDbConnection objConn = new OleDbConnection (strConn))
            {
                objConn.Open ();

                using (OleDbCommand objComm = objConn.CreateCommand ())
                {
                    string username = Request.Form["username"];
                    string password = Request.Form["password"];
                    string encrypt = Request.Form["encrypt"];

                    string strCmd = "SELECT key1, key2, key3, key4 FROM user_key WHERE username = @UN AND password = @P";
                    objComm.Parameters.Add (new OleDbParameter ("UN", username));
                    objComm.Parameters.Add (new OleDbParameter ("P", password));
                    objComm.CommandText = strCmd;

                    using (OleDbDataReader Reader = objComm.ExecuteReader ())
                    {
                        if (Reader.Read ())
                        {
                            int iKey1 = Reader.GetInt32 (Reader.GetOrdinal ("key1"));
                            int iKey2 = Reader.GetInt32 (Reader.GetOrdinal ("key2"));
                            int iKey3 = Reader.GetInt32 (Reader.GetOrdinal ("key3"));
                            int iKey4 = Reader.GetInt32 (Reader.GetOrdinal ("key4"));

                            DateTime now;
                            string strMsg;

                            ComUtils.GetInternetTime (out now, out strMsg);

                            Int32 nettime = (Int32)(ComUtils.ConvertToUnixOfTime (now) / 60);
                            Int32 enc = Tdog.shieldPC (nettime,
                                Convert.ToUInt16 (iKey1),
                                Convert.ToUInt16 (iKey2),
                                Convert.ToUInt16 (iKey3),
                                Convert.ToUInt16 (iKey4));

                            if (enc.ToString ().Equals (encrypt))
                            {
                                Response.Write ("0");
                                Response.End ();
                            }
                            else
                            {
                                Response.Write ("1");
                                Response.End ();
                            }
                        }
                        else
                        {
                            Response.Write ("2");
                            Response.End ();
                        }
                    }
                }
            }
        }
    }
}