# U1000 ASP.NET 回传版

基于 ASP.NET Web Forms / .NET Framework 4.5。将本目录设为 IIS 应用，应用程序池使用 .NET CLR v4.0。需安装与应用程序池位数一致的 Access ACE OLEDB 驱动，并授予应用程序池对 App_Data 的写权限，以支持Demo的演示注册功能。

在 Web.config 中配置 DogFun：1 为 Lock32 登录认证（默认），3 为 SetLimit。LimitFunFlag=1 设置限制，2 查询限制；如果调用设置功能，DynamicPassword 需按加密锁要求填写。结果 POST 到 LockCheck.aspx。本地错误显示在 Error.aspx，SetLimit 结果显示在 LimitResult.aspx。

## 简要部署

1. 在 IIS 中将本目录转换为应用程序，应用程序池选择 .NET CLR v4.0，并确保应用程序池账户可读写 `App_Data`。
2. 确保客户端已安装并启动 U1000 本地服务；`AuthServiceUrl` 默认指向 `http://127.0.0.1:17681/auth_reback.html`。
3. 在 `Web.config` 设置 `LockCheckCallbackUrl` 为浏览器可访问的最终 HTTPS 回调地址，例如 `https://www.suciz.com/U1000_AspNet_reback/LockCheck.aspx`。**这个地址用户根据实际部署情况修改**。使用反向代理时，不能从内部请求地址自动推导该值。
4. 公网 HTTPS 部署保留 `requireSSL="true"`；仅本机 HTTP 调试时可临时改为 `false`，否则 ASP.NET 会话 Cookie 不会在回调时发送。

演示数据库仍使用明文密码；正式部署应改用密码哈希及用户服务器的业务数据库。
