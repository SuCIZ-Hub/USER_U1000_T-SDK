<%@ Page Language="C#" AutoEventWireup="true" CodeBehind="reg.aspx.cs" Inherits="ut5_net.reg" %>

<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd">

<html xmlns="http://www.w3.org/1999/xhtml" >
<head runat="server">
    <title>Reg Page</title>
    <style type="text/css">
        .input_reg{font-size:medium;width:160px}
    #form_reg span{display:block;width:70px;text-align:right;float:left;margin-right:5px;}
    </style>
    <script src="scripts/jquery-1.7.1.js" type="text/javascript"></script>
    <script src="scripts/jquery.validate.js" type="text/javascript"></script>
    <script src="scripts/jquery.metadata.js" type="text/javascript"></script>
    <script src="scripts/jquery.validate.messages_cn.js" type="text/javascript"></script>
</head>
<body>
    <div id="div_form">
    <form id="form_reg" runat="server">
   
    </div>
    <table border="0" cellpadding="0" cellspacing="0" width="1000">
  <!-- fwtable fwsrc="未命名" fwbase="12N9194T-93J.jpg" fwstyle="Dreamweaver" fwdocid = "1274386413" fwnested="0" -->
  <tr>
    <td><img src="image/spacer.gif" width="484" height="1" border="0" alt="" /></td>
    <td><img src="image/spacer.gif" width="343" height="1" border="0" alt="" /></td>
    <td><img src="image/spacer.gif" width="173" height="1" border="0" alt="" /></td>
    <td><img src="image/spacer.gif" width="1" height="1" border="0" alt="" /></td>
  </tr>
  <tr>
    <td colspan="3"><img name="n12N9194T93J_r1_c1" src="image/12N9194T-93J_r1_c1.jpg" width="1000" height="251" border="0" id="n12N9194T93J_r1_c1" alt="" /></td>
    <td><img src="image/spacer.gif" width="1" height="251" border="0" alt="" /></td>
  </tr>
  <tr>
    <td rowspan="2"><img name="n12N9194T93J_r2_c1" src="image/12N9194T-93J_r2_c1.jpg" width="484" height="404" border="0" id="n12N9194T93J_r2_c1" alt="" /></td>
    <td ><p>&nbsp;</p>
      <table width="279" border="0" align="center" cellpadding="0" cellspacing="0">
      <tr>
        <td width="69" align="center"><div align="center" class="STYLE1">用户名</div></td>
        <td width="210" align="center">
              <asp:TextBox ID="username"   CssClass="input_reg" runat="server" Height="12px" Width="148px"></asp:TextBox>
                     
      </tr>
      <tr>
        <td width="69" align="center"><div align="center" class="STYLE1">密码</div></td>
        <td width="210" align="center">
              <asp:TextBox ID="password" TextMode="password" CssClass="input_reg" runat="server" Height="12px" Width="148px"></asp:TextBox>
                     
      </tr>
      <tr>
        <td width="69" align="center"><div align="center" class="STYLE1">key1</div></td>
        <td width="210" align="center">
              <asp:TextBox ID="key1" CssClass="input_reg" runat="server" Height="12px" 
                  Width="148px"></asp:TextBox>
                     
      </tr>
    <tr>
        <td width="69" align="center"><div align="center" class="STYLE1">key2</div></td>
        <td width="210" align="center">
              <asp:TextBox ID="key2" CssClass="input_reg" runat="server" Height="12px" 
                  Width="148px"></asp:TextBox>
                     
      </tr>
       <tr>
        <td width="69" align="center"><div align="center" class="STYLE1">key3</div></td>
        <td width="210" align="center">
              <asp:TextBox ID="key3" CssClass="input_reg" runat="server" Height="12px" 
                  Width="148px"></asp:TextBox>
                     
      </tr> <tr>
        <td width="69" align="center"><div align="center" class="STYLE1">key4</div></td>
        <td width="210" align="center">
              <asp:TextBox ID="key4" CssClass="input_reg" runat="server" Height="12px" 
                  Width="148px"></asp:TextBox>
                     
      </tr>
      <tr>
        <td colspan="2" align="center"><span class="STYLE1">
          </span><span class="STYLE1"><label>          </label>
        </span>          <label><div align="center" class="STYLE1">
            <asp:Button ID="Button1" runat="server" Text="注册" onclick="btn_reg_Click"  />
            </div>
        </label></td>
        </tr>
    </table></td>
     </form>
    <td rowspan="2"><img name="n12N9194T93J_r2_c3" src="image/12N9194T-93J_r2_c3.jpg" width="173" height="404" border="0" id="n12N9194T93J_r2_c3" alt="" /></td>
    <td><img src="image/spacer.gif" width="1" height="188" border="0" alt="" /></td>
  </tr>
  <tr>
    <td><img name="n12N9194T93J_r3_c2" src="image/12N9194T-93J_r7_c2.jpg" width="343" height="216" border="0" id="n12N9194T93J_r3_c2" alt="" /></td>
    <td><img src="image/spacer.gif" width="1" height="216" border="0" alt="" /></td>
  </tr>
</table>
</body>
</html>
