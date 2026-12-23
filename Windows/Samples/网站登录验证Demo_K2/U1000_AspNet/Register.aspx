<%@ Page Language="C#" AutoEventWireup="true" CodeFile="Register.aspx.cs" Inherits="RegisterPage" %>
<!doctype html><html lang="zh-CN"><head runat="server"><meta charset="utf-8" /><title>注册</title></head>
<body><form id="registerForm" runat="server"><h3>注册</h3>
用户名 <asp:TextBox ID="Username" runat="server" MaxLength="255" />
密码 <asp:TextBox ID="RegisterPassword" runat="server" TextMode="Password" MaxLength="255" /><br />
key1 <asp:TextBox ID="Key1" runat="server" /> key2 <asp:TextBox ID="Key2" runat="server" />
key3 <asp:TextBox ID="Key3" runat="server" /> key4 <asp:TextBox ID="Key4" runat="server" />
<asp:Button ID="RegisterButton" runat="server" Text="注册" OnClick="RegisterButton_Click" />
<asp:Literal ID="Message" runat="server" /><br /><a href="Default.aspx">返回登录</a>
</form></body></html>
