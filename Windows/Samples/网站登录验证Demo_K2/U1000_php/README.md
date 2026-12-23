# U1000 普通版 PHP 示例

调用链：`index.php → main.php → 服务调用 auth.html`。

- `dogfun=1`：加密锁调用出错将在本地显示，成功服务将 Lock32 结果 POST 到服务端 `lockcheck.php`校验，根据校验结果进入 `ok.php` 或错误页。
- `dogfun=3`：设置/查询限时限次(K2版本可用)，结果直接显示在本地页面，不回传 PHP。
- 在 `main.php` 中配置 dogfun、sn、funflag 和动态密码。

文件用途：`reg.php` 注册；`db.php`、`key.mdb`、`adodb5/` 提供 Access 数据访问；`shil.php` 提供服务器端算法验证；`secure_random.php` 生成挑战；`session_cookie.php` 配置会话 Cookie；`error1.php`、`error2.php` 显示错误；`ok.php` 是成功后的业务示例。

`key.mdb` 必须使用本目录随附的兼容版；旧版带 `SortOrder[2052]` 文本索引的 MDB 会导致注册写入失败。此示例的 ADOdb `access` 驱动仅支持 Windows，且要求 PHP 启用 ODBC，并安装与 PHP 位数一致的 Microsoft Access ODBC 驱动。`reg.php` 会直接显示连接或写入的具体错误。
