Public Class Form1

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button1.Click
        Dim randnum As Int32, randLock32 As Int32, randShield As Int32, key1 As Int32, key2 As Int32, key3 As Int32, key4 As Int32
        Dim ret As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//test.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        SerialOK = 0
        randShield = 8
        key1 = Convert.ToUInt32(TextBox_key1.Text)
        key2 = Convert.ToUInt32(TextBox_key2.Text)
        key3 = Convert.ToUInt32(TextBox_key3.Text)
        key4 = Convert.ToUInt32(TextBox_key4.Text)

        ListBox1.Items.Clear()
        Randomize()
        randnum = &H7FFFFFFF * (Rnd() * 2 - 1)
        ListBox1.Items.Add("随机数：" + Convert.ToString(randnum))
        TextBox1.Text = Convert.ToString(randnum)

        randShield = ShieldPC(randnum, key1, key2, key3, key4)  '程序函数
        randShield = randShield And &H7FFFFFFF
        ListBox1.Items.Add("shieldpc:" + Convert.ToString(randShield))
        TextBox2.Text = Convert.ToString(randShield)

        ret = Lock32_Function(randnum, randLock32, SerialOK)         '加密锁内部函数
        If 0 = ret Then
            TextBox3.Text = "ERR:0x" + Hex(LYFGetLastErr)
        Else
            TextBox3.Text = Convert.ToString(randLock32)
        End If

        randLock32 = randLock32 And &H7FFFFFFF '只取后31位有效数字
        ListBox1.Items.Add("Lock32_Function:" + Convert.ToString(randLock32))


            If randLock32 = randShield Then

                ListBox1.Items.Add("加密锁校验正确！")
                TextBox4.Text = "加密狗锁检验正确！"
            Else
                TextBox4.Text = "key值错误或加密狗不存在！"
            ListBox1.Items.Add("验证失败")
            End If
    End Sub

    Private Sub button2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button2.Click
        Dim addr, ret, data, Serial, mini As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//writenum.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear() '清空列表框
        ListBox1.Items.Add("写入数值")

        mini = Convert.ToUInt32(textBox_mini.Text)
        addr = Convert.ToInt32(textBox_addr.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        data = Convert.ToInt32(textBox_num.Text)

        ret = WriteLock(addr, data, textBox_password.Text, Serial, mini)
        If ret = 0 Then
            ret = LYFGetLastErr
            ListBox1.Items.Add("写入错误,错误码为" + "ERR:0x" + Hex(ret))
        Else
            ListBox1.Items.Add("写入成功")
            ListBox1.Items.Add("写入地址：" + textBox_addr.Text)
            ListBox1.Items.Add("写入数据：" + textBox_num.Text)
        End If

    End Sub

    Public Sub Checkerror(ByVal ErrorCode As Int32)
        Select Case ErrorCode
            Case -1
                ListBox1.Items.Add("动态库验证失败，请更换为正确的动态库再试！")

            Case -2
                ListBox1.Items.Add("设置期限小于0，请更改后重新设置！")
            Case 0
                ListBox1.Items.Add("key值错误！")

            Case 1
                ListBox1.Items.Add("加密狗使用期限到期，请重新设置后使用！")

            Case 4
                ListBox1.Items.Add("加密狗不存在,请检查加密狗和电脑连接是否完好！")

            Case 6
                ListBox1.Items.Add("密码错误,请更换密码后再试！")

            Case 5
                ListBox1.Items.Add("没有选择限时限次功能！请选择后再试！")

            Case 7
                ListBox1.Items.Add("地址超出允许范围(0-1151)，请更改后重试！")

            Case 9
                ListBox1.Items.Add("加密狗读写频繁，请减慢操作加密狗频率！")
        End Select
        If (ErrorCode > 100) Then
            ListBox1.Items.Add("key值错误，请输入正确的key值重试！")
        End If
    End Sub

    Private Sub button3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button3.Click
        Dim addr, ret, Serial, mini As Int32
        Dim writeStr As String
        Dim readStr As String

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//writestr.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        ListBox1.Items.Add("写入字符串")

        mini = Convert.ToUInt32(textBox_mini.Text)
        addr = Convert.ToInt32(textBox_addr.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        writeStr = textBox_str.Text

        'WriteLock(ByVal uAddr As Integer, ByRef Buffer As String, ByVal pszPsd As String, ByVal uSerial As Long, ByVal Umini As Long) As Boolean
        ret = WriteLock(addr, writeStr, textBox_password.Text, SerialOK, mini)

        '大于4字节字符串的写入与读取
        'writeStr = "a金盾硬件时钟加密锁延续了本系列产品的加密基本要素，高强度算法，支持各种开发语言。"
        'ret = WriteLockEx(addr, writeStr, writeStr.Length, textBox_password.Text, SerialOK, mini)
        'if(ret <> 1) Then
        'MessageBox.Show("写入失败")
        'End If
        'readStr = "0000000000000000000000000000000000000000000000000000000000000000000000000000000000"
        'ret = ReadLockEx(addr, readStr, readStr.Length, textBox_password.Text, SerialOK, mini)
        'if(ret <> 1) Then
        'MessageBox.Show("读取失败")
        'End If
        'MessageBox.Show(readStr)

        If (ret <> 0) Then

            ListBox1.Items.Add("写入成功")
            ListBox1.Items.Add("写入地址：" + textBox_addr.Text)
            ListBox1.Items.Add("写入字符：" + writeStr)
        Else
            ListBox1.Items.Add("写入错误,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
        ListBox1.Items.Add("")
    End Sub

    Private Sub button4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button4.Click
        Dim addr, ret, Serial, mini As Int32
        Dim data As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//readnum.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        ListBox1.Items.Add("读取数值")

        mini = Convert.ToUInt32(textBox_mini.Text)
        addr = Convert.ToInt32(textBox_addr.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)

        ret = ReadLock(addr, data, textBox_password.Text, Serial, mini)
        If (ret <> 0) Then
            ListBox1.Items.Add("读取成功")
            ListBox1.Items.Add("读取地址：" + textBox_addr.Text)
            ListBox1.Items.Add("读取数据：" + Convert.ToString(data))
        Else
            ListBox1.Items.Add("读取错误,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
        ListBox1.Items.Add("")
    End Sub

    Private Sub button5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button5.Click
        Dim addr, ret, Serial, mini As Int32
        Dim readstring As String
        readstring = "0000"

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//readstr.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        ListBox1.Items.Add("读取字符")
           
        mini = Convert.ToUInt32(textBox_mini.Text)
        addr = Convert.ToInt32(textBox_addr.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
           
        ret = ReadLock(addr, readstring, textBox_password.Text, Serial, mini)

        If (ret <> 0) Then
            ListBox1.Items.Add("读取成功")
            ListBox1.Items.Add("读取地址：" + textBox_addr.Text)
            ListBox1.Items.Add("读取字符：" + readstring)
        Else

            ListBox1.Items.Add("读取错误,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
        ListBox1.Items.Add("")
    End Sub

    Private Sub button_SetLock_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button_SetLock.Click
        Dim functioncode, ret, limittime, CounterNum, Serial, mini As Int32
        Dim str As String

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//setlock123.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        CounterNum = Convert.ToUInt32(textBox_Counter_Time.Text)
        limittime = RadioCheck()
        ListBox1.Items.Clear()
        If (limittime = 5) Then
            ListBox1.Items.Add("没有选择限时 限次或最终时间功能，请选择后设置！")
            Return
        Else

            functioncode = 5
            'ret = SetLock(functioncode, limittime, 0, "", textBox_password.Text, Serial, mini)
        End If
        If (limittime = 1) Then
            ret = SetLock(limittime, CounterNum, 0, textBox_qxm.Text, textBox_password.Text, Serial, mini)
        ElseIf (limittime = 2) Then
            ret = SetLock(limittime, CounterNum, 0, textBox_qxm.Text, textBox_password.Text, Serial, mini)
        ElseIf (limittime = 3) Then
            functioncode = 3
            Dim time As DateTime
            Dim NowTime As Integer, LimiTime As Integer

            NowTime = ReadDogTime() '获取从1970年1月1日上午8点到现在时间的秒数

            time = Convert.ToDateTime(dateTimePicker1.Value)

            LimiTime = DateDiff("s", #1/1/1970#, time)
            LimiTime -= 28800 '获取从1970年1月1日上午8点到最终时间的秒数
            CounterNum = LimiTime - NowTime
            If (CounterNum > 0) Then
                ret = SetLock(functioncode, NowTime, LimiTime, textBox_qxm.Text, textBox_password.Text, Serial, mini)
            Else
                str = "设置的最终时间不得小于加密狗当前时间"
                ListBox1.Items.Add("设置的最终时间不得小于加密狗当前时间")
                'MessageBox.Show(str, "错误提示", MessageBoxButtons.OK, MessageBoxIcon.Error)
                Return
            End If

        End If
        If (ret <> 0) Then
            ListBox1.Items.Add("期限设置成功！")
        Else
            ListBox1.Items.Add("期限设置失败,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
        ListBox1.Items.Add("")
    End Sub

    Private Sub button9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button9.Click
        Dim ret, limittime, Serial, mini As Int32
        Dim str As String
        Dim type As Integer

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//setlock0.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        ret = SetLock(6, type, 0, "", textBox_password.Text, Serial, mini) '获取期限类型
        ret = SetLock(0, limittime, 0, "", textBox_password.Text, Serial, mini) '获取期限类型
        str = " "

        If (ret <> 0) Then

            If (type = 2) Then
                str = "在本期限内剩余时间为:" + Convert.ToString(limittime) + "分"

            ElseIf (type = 1) Then
                str = "在本期限内剩余次数为:" + Convert.ToString(limittime) + "次"

            ElseIf (type = 3) Then
                str = "在本期限内剩余时间为:" + Convert.ToString(limittime) + " 分"

            Else
                str = "错误编码：" + Convert.ToString(limittime) + "可能原因为："
                ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
            End If
            ListBox1.Items.Add(str)
        End If
            ListBox1.Items.Add("")
    End Sub

    Private Sub button8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button8.Click
        Dim functionCode, timeLimitCode, Serial, mini, ret As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//setlock4.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        ListBox1.Items.Add("解除期限")
        functionCode = 4 '//解除密码功能号
        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        timeLimitCode = Convert.ToUInt32(TextBox10.Text)
        ret = SetLock(functionCode, 0, timeLimitCode, textBox_qxm.Text, textBox_password.Text, Serial, mini)
        If (ret <> 0) Then
            ListBox1.Items.Add("限制解除成功！")
        Else
            ListBox1.Items.Add("解除失败！错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
    End Sub

    Private Sub button10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button10.Click
        Dim randnum, Serial, mini, lock32, shield, m_key1, m_key2, m_key3, m_key4, flg, ret, count As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//counter.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)

        ListBox1.Items.Clear()
        If (checkBox1.Checked) Then
            flg = 1
        Else
            flg = 0
        End If
        m_key1 = Convert.ToUInt32(TextBox_key1.Text)
        m_key2 = Convert.ToUInt32(TextBox_key2.Text)
        m_key3 = Convert.ToUInt32(TextBox_key3.Text)
        m_key4 = Convert.ToUInt32(TextBox_key4.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        ret = Counter(textBox_password.Text, Serial, mini, flg, count)
        '产生随机数
        Randomize()
        randnum = &H7FFFFFFF * (Rnd() * 2 - 1)
        ret = Lock32_Function(randnum, lock32, Serial)
        shield = shieldpc(randnum, m_key1, m_key2, m_key3, m_key4)
        ListBox1.Items.Add("随机数:" + Convert.ToString(randnum))
        ListBox1.Items.Add("Lock32_Function:" + Convert.ToString(lock32))
        ListBox1.Items.Add("shieldPC:" + Convert.ToString(shield))
        If (lock32 = shield) Then
            ListBox1.Items.Add("加密狗正常！")
            ListBox1.Items.Add("剩余为：" + count.ToString)
        Else
            ListBox1.Items.Add("错误编码：" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
        ListBox1.Items.Add("")
    End Sub


    Public Function RadioCheck()
        If (radioButton1.Checked) Then
            ListBox1.Items.Add("选择了限时功能")
            Return 2
        ElseIf (radioButton2.Checked) Then
            ListBox1.Items.Add("选择了限次功能")
            Return 1
        ElseIf (radioButton3.Checked) Then
            ListBox1.Items.Add("选择了最终时间")
            Return 3
        Else
            Return 5
        End If
    End Function

    Private Sub Form1_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Dim ret As Int32
        ret = InitiateLock(0) '初始化加密锁
        If 0 = ret Then
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If

        ListBox1.Items.Add("测试加密狗合法性")
        Label41.Text = "请输入正确的管理密码(加密狗key值验证和获取序列号不需要密码)，若用到动态密码还需输入正确的Mini值（1-10），详见相关说明文档" + vbNewLine + "同一电脑上实现多狗访问，需提供指定加密狗序列号。关于序列号的使用，请参照相关说明文档" + vbNewLine + "注：序列号输入错误，验证加密狗会失败。如果指定为 0，则程序不针对特定的加密狗操作。"

    End Sub
    Public Function ReadDogTime() '读取加密锁硬件时间
        Dim ret, Serial, mini As Integer
        Dim rtime As Long

        ListBox1.Items.Clear()
        ListBox1.Items.Add("读取时间")

        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)

        ret = ReadTime(rtime, textBox_password.Text, Serial, mini)
        If (ret <> 0) Then
            Return rtime
        Else
            Return String.Format(" 错误编码：" + Convert.ToString(ret))
        End If

    End Function

    Private Sub button6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button6.Click
        Dim ret, Serial, mini, functioncode As Int32, str As String

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//setlock7.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()

        functioncode = 7
        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)

        If (textBox_newpass.Text.Equals("")) Then
            MessageBox.Show("新密码不能为空", "提示信息", MessageBoxButtons.OK, MessageBoxIcon.Information)
            Return
        End If

        If (textBox_newpass.Text <> TextBox6.Text) Then
            MessageBox.Show("新密码与确认新密码不一致，请更改后重试！", "提示信息", MessageBoxButtons.OK, MessageBoxIcon.Warning)
            Return
        End If

        str = "重要提示:" + vbNewLine + "请牢记修改后密码，否则将导致密码相关功能无法使用！" + vbNewLine + "确定修改密码？"
        If (MessageBox.Show(str, "确认信息", MessageBoxButtons.YesNo, MessageBoxIcon.Warning) = DialogResult.No) Then
            ListBox1.Items.Add("放弃密码修改！")
            Return
        End If

        ret = SetLock(functioncode, 0, 0, textBox_newpass.Text, textBox_oldpass.Text, Serial, mini)

        If (ret <> 0) Then
            ListBox1.Items.Add("更改密码")
            ListBox1.Items.Add("密码更改成功")
            ListBox1.Items.Add("更改后的新密码：" + textBox_newpass.Text)
        Else
            ListBox1.Items.Add("更改密码失败,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
        ListBox1.Items.Add("")

    End Sub

    Private Sub button_ReadTime_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button_ReadTime.Click
        Dim ret, Serial, mini As Int32
        Dim dd As Date
        Dim rtime As Long

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//readtime.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        ListBox1.Items.Add("读取时间")

        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)

        ret = ReadTime(rtime, textBox_password.Text, Serial, mini)
        If 0 = ret Then
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
            Exit Sub
        End If
        dd = DateAdd("s", rtime + 28800, #1/1/1970#)

        If (m_bReadDogTime = False) Then
            ListBox1.Items.Add(CStr(dd))
            TextBox7.Text = CStr(dd)
        Else
            ListBox1.Items.Add("时间读取失败," + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
            TextBox7.Text = "时间读取失败"

        End If
    End Sub

    Private Sub button_ReSetTime_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles button_ReSetTime.Click
        Dim ret, Serial, mini As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//resettime.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        ListBox1.Items.Add("重设时间")

        mini = Convert.ToUInt32(textBox_mini.Text)
        Serial = Convert.ToUInt32(TextBox_Serial.Text)

        ret = ResetTime(textBox_password.Text, Serial, mini)
        If (ret <> 0) Then
            ListBox1.Items.Add("重设时间成功")
        Else
            ListBox1.Items.Add("重设时间失败,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If
    End Sub

    Private Sub TabControl1_Selected(ByVal sender As System.Object, ByVal e As System.Windows.Forms.TabControlEventArgs) Handles TabControl1.Selected
        ListBox1.Items.Clear()
        Select Case e.TabPageIndex
            Case 0
                ListBox1.Items.Add("测试加密狗合法性")
            Case 1
                ListBox1.Items.Add("对加密狗进行读写")
                label16.Text = "在地址后的输入框中写入要操作的地址（0-1151）" + vbNewLine + "在数值或字符串输入框中写入数值或字符" + vbNewLine + "点击写入数值或者写入字符进行写入操作" + vbNewLine + "点击读取数值或读取字符完成读取操作" + vbNewLine + "操作成功，信息栏提示操作成功" + vbNewLine + "操作失败，将显示错误码" + vbNewLine + "注：单个地址容量为4字节（数值最大为2147483647字符最大为四个字符或两个汉字） 用户可操作有效地址范围（0-1151） 总容量4K"
            Case 2
                Dim DTtime As DateTime
                DTtime = DateTime.Now
                dateTimePicker1.Value = DTtime
                ListBox1.Items.Add("设置期限")
                TextBox5.Text = "首先选择时间使用方式（限时限次或最终期限功能）" + vbNewLine + "然后在对应输入框中输入要设置的期限值(限时期限值最大为7200分钟（5天）如果大于该值请选择最终时间功能)" + vbNewLine + "点击设置期限完成设置" + vbNewLine + "点击查询剩余按钮查询当前剩余的期限" + vbNewLine + "点击测试期限查看加密期限是否正常使用。若选择限次功能，点击后可使用次数减1。（注：若到期用户可选择弹窗提示或不弹窗提示" + vbNewLine + "点击解除期限解除相应限制。解除期限依赖于期限密码或动态密码，期限密码将一次性永久解除使用限制，而用动态密码解除，则加密锁在解除上一期限的同时会循环设置好下一轮使用期限，动态密码需要结合Mini值使用动态密码的获取及使用请参考相关文档说明" + vbNewLine + "成功给出成功提示，失败给出错误码"
            Case 3
                ListBox1.Items.Add("更改读写密码")
                label29.Text = "在旧密码输入框中输入旧密码" + vbNewLine + "在新密码框中输入新密码（请谨慎使用该功能）" + vbNewLine + "重要提示：新密码必须为8位！请牢记修改后的新密码，否则将无法使用密码相关功能。" + vbNewLine + "点击更改密码完成密码修改" + vbNewLine + "成功给出成功提示，失败显示错误码"
            Case 4
                ListBox1.Items.Add("时间管理")
                label32.Text = "点击读取时间按钮将读取加密狗时间" + vbNewLine + "读取成功将显示加密狗时间读取失败将显示错误码" + vbNewLine + "重设时间用于校正加密狗时间与电脑系统时间同步" + vbNewLine + "密码需要动态密码（在密码输入框中输入动态密码）" + vbNewLine + "一天之内时间最大可调整范围为10分钟，逐天累计" + vbNewLine + "动态密码的获取与使用，详见相关文档" + vbNewLine + "重设成功给出成功提示，失败将显示错误码"
        End Select
        ListBox1.Items.Add("")
    End Sub

    Private Sub LinkLabel1_LinkClicked(ByVal sender As System.Object, ByVal e As System.Windows.Forms.LinkLabelLinkClickedEventArgs) Handles LinkLabel1.LinkClicked
        System.Diagnostics.Process.Start("http://www.cpudog.com")

    End Sub

    Private Sub Button11_Click(ByVal sender As System.Object, ByVal e As System.EventArgs)
        ListBox1.Items.Clear()
    End Sub

    Private Sub TabPage2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles TabPage2.Click

    End Sub

    Private Sub Button12_Click_1(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button12.Click
        Dim sn As Long, mini As Int32
        Dim ret As Int32
        Dim Serial As Int32

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//setlock8.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        Serial = Convert.ToUInt32(TextBox_Serial.Text)
        ListBox1.Items.Clear()
        ListBox1.Items.Add("获取序列号")

        ret = InitiateLock(Serial)
        If (ret = 0) Then
            ret = LYFGetLastErr
            ListBox1.Items.Add("获取序列号失败,ERR:0x" + Hex(ret))
        Else
            ret = SetLock(8, sn, 0, "", textBox_password.Text, SerialOK, mini)
            ListBox1.Items.Add("加密狗序列号为：" + CStr(sn))
        End If

    End Sub

    Private Sub TextBox5_TextChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles TextBox5.TextChanged

    End Sub

    Private Sub label29_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles label29.Click

    End Sub

    Private Sub Button7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button7.Click
        FormUTHLP.strFileName = "..//hlp//errinfo.txt"
        FormUTHLP.ShowDialog()
    End Sub

    Private Sub Button11_Click_1(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button11.Click
        Dim LedOn As Short
        Dim LedTime As Short
        Dim Serial As Long
        Dim Min As Integer
        Dim ret As Integer

        If CheckBox2.Checked Then
            FormUTHLP.strFileName = "..//hlp//setlockled.txt"
            FormUTHLP.ShowDialog()
            Exit Sub
        End If

        ListBox1.Items.Clear()
        LedOn = CInt(TextBox8.Text)
        LedTime = CInt(TextBox9.Text)

        Serial = CLng(TextBox_Serial.Text)
        Min = CInt(textBox_mini.Text)

        If (CheckBox3.Checked) Then
            ret = SetLedTime(LedOn, LedTime, 1, textBox_password.Text, Serial, Min)
        Else
            ret = SetLedTime(LedOn, LedTime, 0, Nothing, Serial, Min)
        End If
        If (ret <> 0) Then
            ListBox1.Items.Add("设置led成功")
        Else
            ListBox1.Items.Add("设置led失败,错误码为" + Convert.ToString(ret) + "原因可能是：")
            ListBox1.Items.Add("ERR:0x" + Hex(LYFGetLastErr))
        End If

    End Sub
End Class
