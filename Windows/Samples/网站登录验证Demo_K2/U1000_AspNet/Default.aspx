<%@ Page Language="C#" AutoEventWireup="true" CodeFile="Default.aspx.cs" Inherits="LoginPage" %>
<!doctype html><html lang="zh-CN"><head runat="server"><meta charset="utf-8" /><title>登录</title></head>
<body><form id="loginForm" runat="server"><h3>加密锁登录</h3>
用户名：<asp:TextBox ID="Username" runat="server" MaxLength="255" /><br />
密码：<asp:TextBox ID="LoginPassword" runat="server" TextMode="Password" MaxLength="255" /><br />
<asp:Button ID="LoginButton" runat="server" Text="登录" OnClick="LoginButton_Click" />
<asp:Literal ID="Message" runat="server" /><br /><a href="Register.aspx">注册</a>
</form></body></html>
