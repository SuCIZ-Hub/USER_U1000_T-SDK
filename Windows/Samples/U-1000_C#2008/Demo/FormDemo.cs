using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;

namespace Demo
{
    public partial class FormDemo : Form
    {
        private ulong serial = 0;
        private int ret = 0;
        public string strFileName = null;
        public string strErr = null;

        public FormDemo()
        {
            InitializeComponent();
        }

        private void Test_Click(object sender, EventArgs e)
        {
            listBox1.Items.Clear();
            uint Serial, lock32, shield;
            lock32 = 0;
            string strErr = null;
            uint m_key1, m_key2, m_key3, m_key4;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\test.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            m_key1 = Convert.ToUInt32(key1.Text);
            m_key2 = Convert.ToUInt32(key2.Text);
            m_key3 = Convert.ToUInt32(key3.Text);
            m_key4 = Convert.ToUInt32(key4.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            //产生随机数
            Random rand = new Random();
            uint y = (uint)rand.Next(0, 2094967295);
            textBox1.Text = y.ToString();
            ret = class_cdllt.Lock32_Function(y,ref lock32,Serial);
            if ( 0 == ret)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                textBox3.Text = strErr;
            }
            else
            {
                textBox3.Text = lock32.ToString();
            }
            
            shield = class_cdllt.ShieldPc(y, m_key1, m_key2, m_key3, m_key4);
            textBox2.Text = shield.ToString();

            listBox1.Items.Add("随机数:" + Convert.ToString(y, 16).ToString());
            listBox1.Items.Add("Lock32_Function:" + Convert.ToString(lock32, 16).ToString());
            listBox1.Items.Add("shieldPC:" + Convert.ToString(shield, 16).ToString());

            if (lock32 == shield)
            {
                listBox1.Items.Add("加密狗验证成功！");
                textBox4.Text = "加密狗验证成功！";
            }
            else
            {
                listBox1.Items.Add("验证失败，错误原因可能是：");
                textBox4.Text = "key值错误或加密狗不存在！";
                Checkerror((int)lock32);
            }
            listBox1.Items.Add("");

        }

        private void button1_Click(object sender, EventArgs e)
        {
            listBox1.Items.Clear();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            int addr, ret, data;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\writenum.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            listBox1.Items.Add("写入数值");
            

            mini = Convert.ToUInt32(textBox_mini.Text);
            addr = Convert.ToInt32(textBox_addr.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            data = Convert.ToInt32(textBox_num.Text);

            unsafe
            {
                ret = class_cdllt.WriteLock(addr, &data, textBox_password.Text, Serial, mini);
            }
            if (ret != 0)
            {
                listBox1.Items.Add("写入成功");
                listBox1.Items.Add("写入地址：" + textBox_addr.Text);
                listBox1.Items.Add("写入数据：" + textBox_num.Text);
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("写入错误,错误码为" + ret + "原因可能是：");
                listBox1.Items.Add(strErr);

                //Checkerror((int)ret);
            }
            listBox1.Items.Add("");
        }

        private void button3_Click(object sender, EventArgs e)
        {
            int addr, ret;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\writestr.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            listBox1.Items.Add("写入字符串");
            
            
            mini = Convert.ToUInt32(textBox_mini.Text);
            addr = Convert.ToInt32(textBox_addr.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            //writeStr = textBox_str.Text;
            uint len = (uint)(textBox_str.Text.Length);
            byte[] writeStr =Encoding.Default.GetBytes (textBox_str.Text);
            unsafe
            {
                fixed (byte* ps = writeStr)
                {
                    ret = class_cdllt.WriteLock(addr, ps, textBox_password.Text, Serial, mini);
                   //ret = class_cdllt.WriteLockEx(addr, ps, len, textBox_password.Text, Serial, mini);//写入大于1个地址（即大于4字节）的字符
                }
            }
            if (ret != 0)
            {
                listBox1.Items.Add("写入成功");
                listBox1.Items.Add("写入地址：" + textBox_addr.Text);
                listBox1.Items.Add("写入字符：" + textBox_str.Text);
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("写入错误,错误码为" + ret + "原因可能是：");
                
                listBox1.Items.Add(strErr);
            }
            listBox1.Items.Add("");
        }

        private void button4_Click(object sender, EventArgs e)
        {
            int addr, ret;
            uint Serial, mini;
            long data;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\readnum.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            listBox1.Items.Add("读取数值");
           

            mini = Convert.ToUInt32(textBox_mini.Text);
            addr = Convert.ToInt32(textBox_addr.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            unsafe
            {
                ret = class_cdllt.ReadLock(addr, &data, textBox_password.Text, Serial, mini);

            }
            if (ret != 0)
            {
                listBox1.Items.Add("读取成功");
                listBox1.Items.Add("读取地址：" + textBox_addr.Text);
                listBox1.Items.Add("读取数据：" + data);
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("读取错误,错误码为" + ret + "原因可能是：");
                listBox1.Items.Add(strErr);
                //Checkerror((int)ret);
            }
            listBox1.Items.Add("");
        }

        private void button5_Click(object sender, EventArgs e)
        {
            int addr, ret;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\readstr.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            listBox1.Items.Add("读取字符");
            

            mini = Convert.ToUInt32(textBox_mini.Text);
            addr = Convert.ToInt32(textBox_addr.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            uint len = (uint)(textBox_str.Text.Length);

            byte[] ch1 = new byte[10];
            unsafe
            {
                fixed (byte* Ptime = ch1)
                {
                    ret = class_cdllt.ReadLock( addr,Ptime, textBox_password.Text, Serial, mini);
                    //ret = class_cdllt.ReadLockEx(addr, Ptime, len, textBox_password.Text, Serial, mini);//读取大于一个地址（即大于4字节）的字符
                }
            }
            ASCIIEncoding AE2 = new ASCIIEncoding();
            char[] CharArray = AE2.GetChars(ch1);
            if (ret != 0)
            {
                listBox1.Items.Add("读取成功");
                listBox1.Items.Add("读取地址：" + textBox_addr.Text);
                listBox1.Items.Add("读取字符：" + string.Format("{0}{1}{2}{3}", CharArray[0], CharArray[1], CharArray[2], CharArray[3]));
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("读取错误,错误码为" + ret + "原因可能是：");
                listBox1.Items.Add(strErr);
                //Checkerror((int)ret);
            }
            listBox1.Items.Add("");

        }

      

        private void tabControl1_Selected(object sender, TabControlEventArgs e)
        {
            listBox1.Items.Clear();
            switch (e.TabPageIndex)
            {
                case 0:
                    listBox1.Items.Add("测试加密狗合法性");
                    break;
                case 1:
                    listBox1.Items.Add("对加密狗进行读写");
                    break;
                case 2:
                    DateTime date = DateTime.Now;
                    dateTimePicker1.Value = date;
                    listBox1.Items.Add("设置期限");
                    textBox5.Text = "首先选择期限使用方式（限时限次或最终期限功能）\r\n然后在对应输入框中输入要设置的期限值\r\n点击“设置期限”完成设置\r\n点击“查询剩余”按钮查询当前剩余的期限\r\n点击“测试期限”查看加密期限是否正常。若选择限次功能，点击后可使用次数减1.（注：若到期用户可选择弹窗提示或不弹窗提示\r\n点击“解除期限”解除相应限制。解除期限依赖于期限密码或动态密码，期限密码将一次性永久解除使用限制，而用动态密码解除，则加密锁在解除上一期限的同时会循环设置好下一轮使用期限，动态密码需要结合Mini值使用动态密码的获取及使用请参考相关文档说明\r\n成功给出成功提示，失败给出错误码";
                    break;
                case 3:
                    listBox1.Items.Add("更改读写密码");
                    label29.Text = "在旧密码输入框中输入旧密码\n在新密码框中输入新密码（请谨慎使用该功能）\n重要提示：新密码必须为8位!请牢记修改后的新密码，否则将无法使用密码相关功能。\n点击更改密码完成密码修改\n成功给出成功提示，失败显示错误码";
                    break;
                case 4:

                    listBox1.Items.Add("时间管理");
                    label32.Text = "点击读取时间按钮将读取加密狗时间\n读取成功将显示加密狗时间读取失败将显示错误码\n重设时间用于校正加密狗时间与电脑系统时间同步\n密码需要动态密码（在密码输入框中输入动态密码）\n一天之内时间最大可调整范围为10分钟，逐天累计\n动态密码的获取与使用，详见相关文档\n重设成功给出成功提示，失败将显示错误码";
                    break;
                default:
                    break;
            }
            listBox1.Items.Add("");

        }

        private void button6_Click(object sender, EventArgs e)
        {
            int ret;
            uint Serial, mini;

            ulong temp = 0;
            int functioncode = 7;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\setlock7.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            if (textBox_newpass.Text.Equals(""))
            {
                MessageBox.Show("新密码不能为空!", "提示信息", MessageBoxButtons.OK, MessageBoxIcon.Information);
                return;
            }
            if (textBox6.Text != textBox_newpass.Text)
            {
                MessageBox.Show("新密码与确认新密码不一致，请更改后重试！","提示信息",MessageBoxButtons.OK,MessageBoxIcon.Information);
                return;
            }
            if (MessageBox.Show("重要提示：\n请牢记修改后的密码，否则将导致一些密码相关功能无法使用\n确定修改？", "确认提示", MessageBoxButtons.OKCancel,MessageBoxIcon.Exclamation) != DialogResult.OK)
            {
                listBox1.Items.Add("没有进行密码修改！");
                return;
            }

            ret = class_cdllt.SetLock(functioncode,ref temp, 0, textBox_newpass.Text, textBox_oldpass.Text, Serial, mini);
            if (ret != 0)
            {
                listBox1.Items.Add("更改密码");
                listBox1.Items.Add("密码更改成功");
                listBox1.Items.Add("更改后的新密码：" + textBox_newpass.Text);
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("更改密码失败,错误码为" + ret + "原因可能是：");
                listBox1.Items.Add(strErr);
            }

            listBox1.Items.Add("");


        }

        private void Form1_Load(object sender, EventArgs e)
        {
            listBox1.Items.Add("测试加密狗合法性");
            radioButton2.Checked = true;
            DateTime date = DateTime.Now;
            dateTimePicker1.Value = date;
            string strErr = null;
            ret = class_cdllt.InitiateLock(serial);//初始化加密锁
            if (0 == ret)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add(strErr);
            }
            label41.Text = "请输入正确的管理密码(加密狗key值验证和获取序列号不需要密码)，若用到动态密码还需输入正\n确的Mini值（1-10），详见相关说明文档\n同一电脑上实现多狗访问，需提供指定加密狗序列号。关于序列号的使用，请参照相关说明文档\n注：序列号输入错误，验证加密狗会失败。如果指定为“0”，则程序不针对特定的加密狗操作。";
        }

        private void button7_Click(object sender, EventArgs e)
        {
            Application.Exit();
        }

        private void button_ReadTime_Click(object sender, EventArgs e)
        {
            UInt32 time32=0;

            listBox1.Items.Clear();
            listBox1.Items.Add("读取时间");


            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\readtime.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }
            ret=class_cdllt.ReadTime(ref time32, textBox_password.Text, 0, 0);
            DateTime time=new DateTime(1970,1,1).AddSeconds(time32).AddHours(8);

            if (ret!= 1)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("时间读取失败," + time);
                textBox7.Text = "时间读取失败," + strErr;

            }
            else
            {
                listBox1.Items.Add(time.ToString());
                textBox7.Text = time.ToLongDateString() + time.ToLongTimeString();

            }

            listBox1.Items.Add("");
        }

        private void button_ReSetTime_Click(object sender, EventArgs e)
        {
            int ret;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\resettime.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            listBox1.Items.Add("重设时间");
            

            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            ret = class_cdllt.ResetTime(textBox_password.Text, Serial, mini);

            if (ret != 0)
            {
                listBox1.Items.Add("重设时间成功");
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("重设时间失败,错误码为" + ret + "原因可能是：");
                listBox1.Items.Add(strErr);
            }
            listBox1.Items.Add("");
        }

        private void button8_Click(object sender, EventArgs e)
        {
            int functioncode;
            int limittime;
            ulong CounterNum;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\setlock123.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            
            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            CounterNum = Convert.ToUInt32(textBox_Counter_Time.Text);

            limittime = RadioCheck();

            if (limittime == 5)
            {
                listBox1.Items.Add("没有选择限时 限次或最终时间功能，请选择后设置！");
                return;
            }
            else if (limittime == 1)//功能号:1设置时钟锁期限，类型为计次
            {
                ret = class_cdllt.SetLock(limittime, ref CounterNum, 0,textBox_qxm.Text, textBox_password.Text, Serial, mini);
                if (0 == ret)
                {
                    strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                    listBox1.Items.Add("设置计次类型失败" + strErr);
                }
                else
                {
                    listBox1.Items.Add(CounterNum.ToString() + "次");
                }
                
            }

            if (limittime == 2)//功能号:2设置时钟锁期限，类型为计时类型
            {
                ret = class_cdllt.SetLock(limittime, ref CounterNum, 0, textBox_qxm.Text, textBox_password.Text, Serial, mini);
                if (0 == ret)
                {
                    strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                    listBox1.Items.Add("设置计时类型失败" + strErr);
                } 
                else
                {
                    listBox1.Items.Add(CounterNum.ToString() + "分");
                }
                
            }
            else if (limittime == 3)//功能号:3设置时钟锁期限，类型为最终期限
            {
                functioncode = 3;
                ulong NowTime;

                NowTime = ReadDogTime();

                DateTime time = Convert.ToDateTime(dateTimePicker1.Value);
                DateTime timestart = new DateTime(1970,1,1).AddHours(8);
                TimeSpan time_t = time - timestart;

                uint LimiTime = (uint)time_t.TotalSeconds;
                ret = class_cdllt.SetLock(functioncode, ref NowTime, LimiTime, textBox_qxm.Text, textBox_password.Text, Serial, mini);
                if (0 == ret)
                {
                    strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                    listBox1.Items.Add("设置计时类型最终期限失败" + strErr);
                } 

            }
            if (ret != 0)
            {
                listBox1.Items.Add("全部期限已设置成功！");
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("期限设置失败");
            }
            listBox1.Items.Add("");
        }

        public int RadioCheck()
        {
            if (radioButton1.Checked)
            {
                listBox1.Items.Add("选择了限时功能");
                return 2;
            }
            else if (radioButton2.Checked)
            {
                listBox1.Items.Add("选择了限次功能");
                return 1;
            }
            else if (radioButton3.Checked)
            {
                listBox1.Items.Add("选择了最终时间");
                return 3;
            }
            return 5;
        }
        public uint ReadDogTime()
        {
            uint time32 = 0;
            ret = class_cdllt.ReadTime(ref time32, textBox_password.Text, 0, 0);
            return time32;
        }

        private void button8_Click_1(object sender, EventArgs e)
        {
            int functionCode = 4;//解除密码功能号
            uint timeLimitCode = 1;
            ulong temp = 1;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\setlock4.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            listBox1.Items.Add("解除期限");
            
            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            timeLimitCode = Convert.ToUInt32(textBox10.Text);
            int retVal = class_cdllt.SetLock(functionCode, ref temp, timeLimitCode, textBox_qxm.Text, textBox_password.Text, Serial, mini);
            if (retVal != 1)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("解除失败！错误码为" + retVal + "原因可能是：");
                listBox1.Items.Add(strErr);
                //Checkerror(retVal);
            }
            else
            {
                listBox1.Items.Add("限制解除成功！");
            }
        }

        private void button9_Click(object sender, EventArgs e)
        {
            ulong retval = 0;
            ulong limittime = 0;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\setlock0.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();
            
            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            ret = class_cdllt.SetLock(6, ref limittime, 0, "", textBox_password.Text, Serial, mini);//获取期限类型
            if (0 == ret)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("获取期限类型" + strErr);
            }

            ret = class_cdllt.SetLock(0, ref retval, 0, "", textBox_password.Text, Serial, mini);//获取期限
            if (0 == ret)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("获取期限失败" + strErr);
            } 
            string str;
            str = " ";

            if (retval >= 0)
            {
                if (limittime == 2)
                {
                    str = "在本期限内剩余时间:" + Convert.ToString(retval) + "分";
                }
                else if (limittime == 1)
                {
                    str = "在本期限内剩余次数:" + Convert.ToString(retval) + "次";
                }
                else if (limittime == 3)
                {
                    str = "在本期限内剩余时间:" + Convert.ToString(retval) + " 分";
                }

                listBox1.Items.Add(str);

            }
            else
                listBox1.Items.Add("错误编码：" + retval);
            listBox1.Items.Add("");

        }

        private void button10_Click(object sender, EventArgs e)
        {
            ulong LockData = 0;
            uint Serial, mini;
            uint lock32, shield;
            uint m_key1, m_key2, m_key3, m_key4;
            uint flg;
            int ret;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\counter.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            lock32 = 0;
            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            listBox1.Items.Clear();
            if (checkBox1.Checked)
            {
                flg = 1;
            }
            else
            {
                flg = 0;
            }
            m_key1 = Convert.ToUInt32(key1.Text);
            m_key2 = Convert.ToUInt32(key2.Text);
            m_key3 = Convert.ToUInt32(key3.Text);
            m_key4 = Convert.ToUInt32(key4.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            ret = class_cdllt.Counter(textBox_password.Text, Serial, mini, flg, ref LockData);


            //产生随机数
            Random rand = new Random();
            uint y = (uint)rand.Next(0, 2094967295);
            //lock32 = class_cdllt.Lock32_Function(y, Serial);

            ret = class_cdllt.Lock32_Function(y, ref lock32, Serial);
            if (0 == ret)
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
            } 
            shield = class_cdllt.ShieldPc(y, m_key1, m_key2, m_key3, m_key4);
            listBox1.Items.Add("随机数:" + Convert.ToString(y, 16).ToString());
            listBox1.Items.Add("Lock32_Function:" + Convert.ToString(lock32, 16).ToString());
            listBox1.Items.Add("shieldPC:" + Convert.ToString(shield, 16).ToString());
            if (lock32 == shield)
            {
                listBox1.Items.Add("加密狗正常！" + LockData.ToString());
            }
            else
            {
                strErr = "ERR:0x" + string.Format("{0:X00}", class_cdllt.LYFGetLastErr());
                listBox1.Items.Add("错误编码：" + ret + "原因可能是：");
                listBox1.Items.Add(strErr);
                //Checkerror(ret);
            }
            listBox1.Items.Add("");
        }

        private void button11_Click(object sender, EventArgs e)
        {
            uint Serial, mini;
            string pwd;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\setlock8.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            listBox1.Items.Clear();//清空信息栏
            listBox1.Items.Add("获取序列号");
            
            
            ret = 0;
            pwd = textBox_password.Text;
            mini = Convert.ToUInt32(textBox_mini.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);

            ret = class_cdllt.InitiateLock(serial);//初始化加密锁

            ret = class_cdllt.SetLock(8, ref serial, 0, "", pwd, Serial, mini);//获取序列号
            if(ret != 0)
            {
                listBox1.Items.Add("" + serial);
                listBox1.Items.Add("");
            }
            else
            {
                listBox1.Items.Add("错误编码：" + ret + "原因可能是：");
                 Checkerror(ret);
            }
          
        }

        public void Checkerror(int ErrorCode)
        {
            switch (ErrorCode)
            {
                case -1:
                    listBox1.Items.Add("动态库验证失败，请更换为正确的动态库再试！");
                    break;
                case -2:
                    listBox1.Items.Add("设置期限小于0，请更改后重新设置！");
                    break;
                case 0:
                    listBox1.Items.Add("key值错误！");
                    break;
                case 1:
                    listBox1.Items.Add("加密狗使用期限到期，请解除或重新设置使用期限！");
                    break;
                case 4:
                    listBox1.Items.Add("加密狗不存在,请检查加密狗和电脑连接是否完好！");
                    break;
                case 6:
                    listBox1.Items.Add("密码错误,请更换密码后再试！");
                    break;
                case 5:
                    listBox1.Items.Add("没有选择限时限次功能！请选择后再试！");
                    break;
                case 7:
                    listBox1.Items.Add("地址超出允许范围(0-2005)，请更改后重试！");
                    break;
                case 9:
                    listBox1.Items.Add("加密狗读写频繁，请减慢操作加密狗频率！");
                    break;
                default:
                    break;
            }
            if (ErrorCode > 100)
                listBox1.Items.Add("key值错误，请输入正确的key值重试！");
        }

        private void label25_Click(object sender, EventArgs e)
        {

        }

        private void radioButton1_CheckedChanged(object sender, EventArgs e)
        {
            
        }

        private void textBox_Counter_Time_TextChanged(object sender, EventArgs e)
        {

        }

        private void tabPage3_Click(object sender, EventArgs e)
        {

        }

        private void button1_Click_1(object sender, EventArgs e)
        {
            strFileName = ".\\hlp\\errinfo.txt";
            HelpForm hlp = new HelpForm();
            hlp.Owner = this;
            hlp.ShowDialog();
        }

        private void button7_Click_1(object sender, EventArgs e)
        {
            UInt32 LedOn, Led_Time;
            int ret;
            string strPwd;
            uint Serial, mini;

            if (checkBox2.Checked)
            {
                strFileName = ".\\hlp\\setlockled.txt";
                HelpForm hlp = new HelpForm();
                hlp.Owner = this;
                hlp.ShowDialog();

                return;
            }

            strPwd = textBox_password.Text;
            LedOn = Convert.ToUInt32(textBox8.Text);
            Led_Time = Convert.ToUInt32(textBox9.Text);
            Serial = Convert.ToUInt32(TextBox_Serial.Text);
            mini = Convert.ToUInt32(textBox_mini.Text);
            strPwd = textBox_password.Text.ToString();

            if (checkBox3.Checked)
            {
                ret = class_cdllt.SetLedTime(LedOn, Led_Time, 1, strPwd, Serial, mini);
            }
            else
            {
                ret = class_cdllt.SetLedTime(LedOn, Led_Time, 0, null, Serial, mini);
            }
            if (ret == 1)
            {
                listBox1.Items.Add("设置Led成功");
            }
            else
            {
                listBox1.Items.Add("设置失败");
            }
        }
    }
}