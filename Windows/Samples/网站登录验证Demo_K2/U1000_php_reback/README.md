# U1000 回传版 PHP 示例

调用链：`index.php → main.php → 加密锁调用入口 auth_reback.html → lockcheck.php`。

- `dogfun=1`：校验 Lock32，成功进入 `ok.php`。
- `dogfun=3`：限时限次设置/查询（K2版本可用），结果进入 `limitResult.php`显示；
- 本地调用失败时，`lockcheck.php` 接收错误信息并转到 `error2.php`。
- 在 `main.php` 中配置 dogfun、sn、funflag 和动态密码。

文件：`reg.php` 注册；`db.php`、`key.mdb`、`adodb5/` 提供 Access 数据访问；`shil.php` 提供服务端算法校验；`secure_random.php` 生成挑战；`session_cookie.php` 配置会话 Cookie；`error1.php`、`error2.php` 显示错误；`ok.php` 是业务示例。ADOdb 含动态加载，保留完整依赖库。正式部署时，用户使用目标部署服务器的数据库。

此版本需要接收 status、dogfun 和本地错误信息，与普通版的回调处理机制不同；
