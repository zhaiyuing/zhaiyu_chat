windows调试使用方法：
1.启动redis：使用redis的wendows服务（https://github.com/tporadowski/redis），将redis.windows.conf的端口和密码改为所用端口和密码。打开cmd进redis服务文件夹，输入.\redis-server.exe .\redis.windows.conf
2.启动verifyserver：进入项目的VerifyServer文件夹内使用cmd输入npm run serve
3.在电脑设置-服务中找到mysql并启动，打开mysql客户端(如navicat)并按所用端口和密码连接数据库后可查看数据库
4.启动gateserver：使用ide(如vs 2022)打开GateServer文件夹并运行
5.启动gateserver：使用ide(如vs 2022)打开StatusServer文件夹并运行
5.启动客户端：使用Qt打开zhaiyuchat_client文件夹并运行
