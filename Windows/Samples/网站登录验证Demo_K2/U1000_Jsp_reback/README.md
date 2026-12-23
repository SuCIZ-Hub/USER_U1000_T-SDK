# U1000 JSP 回传版

U1000_JSP_Tomcat8 和 U1000_JSP_Tomcat9 分别适用于 Tomcat 8、9，均使用 Java 8。进入对应项目执行 mvn package，将 target 下的 WAR 部署到 Tomcat。演示注册功能会写入解压后的 WEB-INF/key.mdb，Tomcat 运行账号需要写权限。

配置文件是各项目的 src/main/resources/u1000.properties。dogfun=1 为 Lock32 登录认证（默认），dogfun=3 为 SetLimit；limit.funflag=1 设置限制，2 查询限制；如果调用设置功能，limit.password按加密锁要求填写。修改配置后需重新打包。加密锁调用结果将 POST 到 /lockcheck；本地错误显示在 error.jsp，SetLimit 结果显示在 limit-result.jsp。

登录页请使用最终 HTTPS 地址，确保自动生成的回调 URL 不发生重定向。Tomcat 9 使用 Session 保存挑战；Tomcat 8 演示版为兼容旧 Cookie 行为，使用当前应用实例的内存及一次性 authid。两版均按单实例演示部署。
