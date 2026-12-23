<%@ Page Language="C#" AutoEventWireup="true" CodeBehind="Default.aspx.cs" Inherits="ut5_net.Default" %>

<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd">

<html xmlns="http://www.w3.org/1999/xhtml">
<head runat="server">
    <title>Login Page</title>
    <style type="text/css">
        .hide {
            display: none;
        }

        #username, #password {
            font-size: medium;
            width: 160px;
        }
        /*调整input框字体*/
        #head {
            border-bottom: 1px #000;
        }
    </style>
    <script src="scripts/jquery-1.7.1.js" type="text/javascript"></script>
    <script src="scripts/jquery.validate.js" type="text/javascript"></script>
    <script src="scripts/jquery.metadata.js" type="text/javascript"></script>
    <!-- 验证中文提示 -->

    <script type="text/javascript">
        function isLoadPlug_in() {
            var oJson = { "function": "" };
            var sJson = JSON.stringify(oJson);

            $.ajax(
            {
                url: 'http://127.0.0.1:17681',
                data: 'json=' + sJson,
                dataType: "jsonp",
                jsonp: "callback",
                jsonpCallback: "jsonpcallback",
                cache: false,
                timeout: 1000,
                error: function () {
                    alert("未检测到控件（提示下载）");
                    window.location.href = "./ZFDetectServer.exe";//下载控件
                },
                success: function (msg) {
                    //alert('控件加载成功');
                }
            });
        }
        isLoadPlug_in();
        $(function () {
            $.get("getRandom.aspx?" + new Date(),
                function (data, textStatus) {
                    $("#rand").val(data);
                }
            )
        });
    </script>
    
    <script type="text/javascript" >

        var validate = false;   //是否已经得到加密锁返回值，启动页面时，默认为false;

        function Lock32_Function(rand, sn) {
            var sn = 0; //默认第一把锁
            var oJson = { "function": "InitiateLock", "sn": sn };
            var sJson = JSON.stringify(oJson);

            var sStatus;
            $.ajax(
            {
                url: 'http://127.0.0.1:17681',
                data: 'json=' + sJson,
                dataType: "jsonp",
                jsonp: "callback",
                jsonpCallback: "jsonpcallback",
            }).
            done(function (ojson) {
                if (ojson[0].ret == true) {
                    var oJsonLock = { "function": "Lock32_Function", "sn": sn, "rand": rand };
                    var sJsonLock = JSON.stringify(oJsonLock);
                    $.ajax(
                    {
                        url: 'http://127.0.0.1:17681',
                        data: 'json=' + sJsonLock,
                        dataType: "jsonp",
                        jsonp: "callback",
                        jsonpCallback: "jsonpcallback"
                    }).
                    done(function (ojson) {
                        var sjson = JSON.stringify(ojson[0]);
                        sStatus += sjson;
                        socket_suciz_lock32 = ojson[0].lock;

                        ////ajax得到加密锁返回值后，设置validate,并模拟一次点击
                        //当再次进入sub()时，由validate已被设置，会把表单提交到服务器
                        validate = true;
                        document.getElementById("randlock32").value = socket_suciz_lock32;
                        document.getElementById("btn_login").click();   
                    }).error(function (err) {
                        alert(err.data);
                    });
                }
            }).error(function (err) {
                alert(err.data);
            });
        }
	

        var username;
        var password;
        function sub() {
            if (validate) {
                //如果validate为真，表示已经获取加密锁信息，可以提交到服务器；
                return true;
            } else {
                //点击登录时，如果validate为false,表示需要获取加密锁信息
                Lock32_Function(document.getElementById("rand").value, 0);
                return false;
            }
            
        }

    </script>
</head>
<body>
    <div id="div_obj"></div>
    <a id="link" href="cdll9x.exe"></a>

    <div id="div_form">
        <form id="form_login" runat="server">
            <asp:Label ID="rand" runat="server" CssClass="hide"></asp:Label>
            <!-- 保存$.get获得的随机数这里使用css来模拟隐藏的表单域 -->
            <input id="randlock32" name="randlock32" type="hidden" value="0" />
            <!-- 保存lock32function的结果 -->
    </div>
    <label></label>
    <table border="0" cellpadding="0" cellspacing="0" width="1000">
        <!-- fwtable fwsrc="未命名" fwbase="12N9194T-93J.jpg" fwstyle="Dreamweaver" fwdocid = "1670332187" fwnested="0" -->
        <tr>
            <td>
                <img src="image/spacer.gif" width="484" height="1" border="0" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="113" height="1" border="0" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="154" height="1" border="0" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="77" height="1" border="0" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="172" height="1" border="0" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="1" height="1" border="0" alt="" /></td>
        </tr>
        <tr>
            <td colspan="5">
                <img name="n12N9194T93J_r1_c1" src="image/12N9194T-93J_r1_c1.jpg" width="1000" height="252" border="0" id="n12N9194T93J_r1_c1" alt="" /></td>
            <td>
                <img src="spacer.gif" width="1" height="252" border="0" alt="" /></td>
        </tr>
        <tr>
            <td rowspan="6">
                <img name="n12N9194T93J_r2_c1" src="image/12N9194T-93J_r2_c1.jpg" width="484" height="403" border="0" id="n12N9194T93J_r2_c1" alt="" /></td>
            <td colspan="3">
                <img name="n12N9194T93J_r2_c2" src="image/12N9194T-93J_r2_c2.jpg" width="344" height="44" border="0" id="n12N9194T93J_r2_c2" alt="" /></td>
            <td rowspan="6">
                <img name="n12N9194T93J_r2_c5" src="image/12N9194T-93J_r2_c5.jpg" width="172" height="403" border="0" id="n12N9194T93J_r2_c5" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="1" height="44" border="0" alt="" /></td>
        </tr>
        <tr>
            <td rowspan="4">
                <img name="n12N9194T93J_r3_c2" src="image/12N9194T-93J_r3_c2.jpg" width="113" height="142" border="0" id="n12N9194T93J_r3_c2" alt="" /></td>
            <td>
                <asp:TextBox ID="username" runat="server" Width="148px" Height="12px"></asp:TextBox>

                <!--<img name="n12N9194T93J_r3_c3" src="image/12N9194T-93J_r3_c3.jpg" width="154" height="20" border="0" id="n12N9194T93J_r3_c3" alt="" />-->
            </td>
            <td rowspan="4">
                <img name="n12N9194T93J_r3_c4" src="image/12N9194T-93J_r3_c4.jpg" width="77" height="142" border="0" id="n12N9194T93J_r3_c4" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="1" height="20" border="0" alt="" /></td>
        </tr>
        <tr>
            <td>
                <img name="n12N9194T93J_r4_c3" src="image/12N9194T-93J_r4_c3.jpg" width="154" height="12" border="0" id="n12N9194T93J_r4_c3" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="1" height="12" border="0" alt="" /></td>
        </tr>
        <tr>
            <td>
                <asp:TextBox ID="password" runat="server" TextMode="Password" Height="13px"
                    Width="148px"></asp:TextBox>
                <!--<img name="n12N9194T93J_r5_c3" src="image/12N9194T-93J_r5_c3.jpg" width="154" height="20" border="0" id="n12N9194T93J_r5_c3" alt="" />-->
            </td>
            <td>
                <img src="image/spacer.gif" width="1" height="20" border="0" alt="" /></td>
        </tr>
        <tr>
            <td background="image/12N9194T-93J_r6_c3.jpg">
                <label>
                    <asp:Button ID="btn_login" runat="server" Text="登录" OnClick="btn_login_Click" OnClientClick="return sub();" />
                    <asp:HyperLink ID="reg" runat="server" NavigateUrl="~/reg.aspx">注册</asp:HyperLink>
                    &nbsp;
                </label>
            </td>
            <td>
                <img src="spacer.gif" width="1" height="90" border="0" alt="" /></td>
        </tr>
        <tr>
            </form>
    <td colspan="3">
        <img name="n12N9194T93J_r7_c2" src="image/12N9194T-93J_r7_c2.jpg" width="344" height="217" border="0" id="n12N9194T93J_r7_c2" alt="" /></td>
            <td>
                <img src="image/spacer.gif" width="1" height="217" border="0" alt="" /></td>
        </tr>
    </table>
</body>
</html>
