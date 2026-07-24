using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;

using System.IO;

namespace Demo
{
    public partial class HelpForm : Form
    {
        private string strFielName2;
        public TextReader r;

        public HelpForm()
        {
            InitializeComponent();
        }

        private void HelpForm_Load(object sender, EventArgs e)
        {
            FormDemo hf;
            hf = (FormDemo)this.Owner;
            strFielName2 = hf.strFileName;

            r = new StreamReader(strFielName2, Encoding.Default);
			richTextBox1.Text = r.ReadToEnd();
			r.Close();	
        }
    }
}
