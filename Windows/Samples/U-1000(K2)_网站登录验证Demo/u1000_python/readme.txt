本例测试环境使用的是 python3.5 、python3.6 以及 python2.7.15 ，其他 python 版本没有测试。
但理论上支持 django1.10.3 到 django1.11.13 版本的 python 都可以。

要在 django2.0 以上版本中运行，请自行调整 urls.py 以适配 django2.0。

没有启用超级管理员，所以后台实际上是访问不了的，需要的话自行设置。

四个 Key 是以明文形式放置在数据库中的，为了更安全，可以将其当做密码来存放。

如果您不熟悉 django ,按照下列步骤进行本地测试：

1. 安装好 python 后，执行下面指令安装 django：
pip install django==1.11.13

2. 从 CMD 进入工程目录，即有 manage.py 的目录，执行下面指令开启本地服务：
python manage.py runserver 127.0.0.1:8000
如果端口被占用可以更换一个。