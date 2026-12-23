using System;
using System.Data.OleDb;
using System.Web.UI;

public partial class RegisterPage : Page
{
    protected void Page_Load(object sender, EventArgs e) { AuthSupport.DisableCache(Response); }
    protected void RegisterButton_Click(object sender, EventArgs e)
    {
        int k1, k2, k3, k4; string username=Username.Text.Trim(), password=RegisterPassword.Text;
        if (username.Length==0 || password.Length==0 || !Int32.TryParse(Key1.Text,out k1) ||
            !Int32.TryParse(Key2.Text,out k2) || !Int32.TryParse(Key3.Text,out k3) || !Int32.TryParse(Key4.Text,out k4))
        { Message.Text="<span style='color:#c00'>\u8bf7\u5b8c\u6574\u586b\u5199\u5408\u6cd5\u7684\u6ce8\u518c\u4fe1\u606f\u3002</span>"; return; }
        if (k3 == 0 || k4 == 0) { Message.Text="<span style='color:#c00'>key3 \u548c key4 \u4e0d\u80fd\u4e3a 0\u3002</span>"; return; }
        using (OleDbConnection connection=AuthSupport.OpenDatabase())
        {
            using (var check=new OleDbCommand("SELECT COUNT(*) FROM user_key WHERE [username]=?",connection))
            {
                check.Parameters.Add("@username",OleDbType.VarWChar,255).Value=username;
                if (Convert.ToInt32(check.ExecuteScalar())>0) { Message.Text="<span style='color:#c00'>\u7528\u6237\u540d\u5df2\u5b58\u5728\u3002</span>"; return; }
            }
            using (var insert=new OleDbCommand("INSERT INTO user_key VALUES (?, ?, ?, ?, ?, ?)",connection))
            {
                insert.Parameters.Add("@username",OleDbType.VarWChar,255).Value=username;
                insert.Parameters.Add("@password",OleDbType.VarWChar,255).Value=password;
                insert.Parameters.Add("@k1",OleDbType.Integer).Value=k1; insert.Parameters.Add("@k2",OleDbType.Integer).Value=k2;
                insert.Parameters.Add("@k3",OleDbType.Integer).Value=k3; insert.Parameters.Add("@k4",OleDbType.Integer).Value=k4;
                insert.ExecuteNonQuery();
            }
        }
        Response.Redirect("Default.aspx",true);
    }
}
