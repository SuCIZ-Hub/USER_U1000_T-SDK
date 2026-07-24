package DLL;
import java.awt.BorderLayout;
import javax.swing.JScrollPane;
import javax.swing.JTextArea;

import javax.swing.WindowConstants;
import javax.swing.SwingUtilities;


/**
* This code was edited or generated using CloudGarden's Jigloo
* SWT/Swing GUI Builder, which is free for non-commercial
* use. If Jigloo is being used commercially (ie, by a corporation,
* company or business for any purpose whatever) then you
* should purchase a license for each developer using Jigloo.
* Please visit www.cloudgarden.com for details.
* Use of Jigloo implies acceptance of these licensing terms.
* A COMMERCIAL LICENSE HAS NOT BEEN PURCHASED FOR
* THIS MACHINE, SO JIGLOO OR THIS CODE CANNOT BE USED
* LEGALLY FOR ANY CORPORATE OR COMMERCIAL PURPOSE.
*/
public class SetLed extends javax.swing.JFrame {
	private JScrollPane jScroll_SetLed;
	private JTextArea jTextArea_SetLed;

	/**
	* Auto-generated main method to display this JFrame
	*/
	public static void main(String[] args) {
		SwingUtilities.invokeLater(new Runnable() {
			public void run() {
				SetLed inst = new SetLed();
				inst.setLocationRelativeTo(null);
				inst.setVisible(true);
			}
		});
	}
	
	public SetLed() {
		super();
		initGUI();
	}
	
	private void initGUI() {
		try {
			setDefaultCloseOperation(WindowConstants.DISPOSE_ON_CLOSE);
			{
				jScroll_SetLed = new JScrollPane();
				getContentPane().add(jScroll_SetLed, BorderLayout.CENTER);
				{
					jTextArea_SetLed = new JTextArea();
					jScroll_SetLed.setViewportView(jTextArea_SetLed);
					jTextArea_SetLed.setText("  public native boolean SetLedTime(long Led_on ,\r\n            long Led_Time, \r\n            boolean flag, \r\n            String password, \r\n            long uSerial,\r\n            long uMini);\r\n  /**********************************************************************************/\r\n  /* Led_On,\u8bbe\u7f6e\u4e00\u4e2aLed\u7684\u4eae\u706d\u5468\u671f\u4e2d\uff0cLed\u706f\u70b9\u4eae\u7684\u65f6\u95f4\uff0c\u5355\u4f4d\u4e3a50ms                    */\r\n  /* Led_Time, \u8bbe\u7f6e\u4e00\u4e2aLed\u706f\u7684\u4eae\u706d\u5468\u671f\uff0c\u5355\u4f4d\u4e3a50ms                                  */\r\n  /* \u8bf4\u660e\uff1aLed_On\u4e0d\u80fd\u5927\u4e8eLed_Time,\u5426\u5219\u4f1a\u8fd4\u56de\u53c2\u6570\u9519\u8bef                                */\r\n  /* Led_On\u53ef\u4ee5\u7b49\u4e8eLed_Time,\u6b64\u65f6\uff0c\u706f\u5e38\u4eae                                            */\r\n  /* flag\u4e3a0\u65f6\uff0c\u5ffd\u7565\u5bc6\u7801\uff0c\u6b64\u65f6password\u53c2\u6570\u5ffd\u7565\uff0c                                    */\r\n  /*            \u51fd\u6570\u8c03\u7528\u6210\u529f\u4f1a\u4e34\u65f6\u6539\u53d8Led\u7684\u4eae\u706d\u5468\u671f                                 */\r\n  /* flag\u4e3a1\u65f6\uff0c\u4f1a\u9a8c\u8bc1\u5bc6\u7801\uff0c                                                        */\r\n  /*            \u82e5\u5bc6\u7801\u9519\u8bef\uff0c\u4f1a\u8bbe\u7f6e\u5931\u8d25                                              */\r\n  /*            \u82e5\u5bc6\u7801\u9a8c\u8bc1\u5b8c\u6210\uff0c\u4f1a\u6c38\u4e45\u6539\u53d8Led\u706f\u7684\u4eae\u706d\u5468\u671f                       */\r\n  /* \u8fd4\u56de\u503c\u4e3a\u771f\u65f6\u6210\u529f\uff0c\u5426\u5219\u5931\u8d25\uff0cLYFGetLastError()\u8fd4\u56de\u9519\u8bef\u53f7                        */\r\n  /**********************************************************************************/\r\n  \u793a\u4f8b\uff1a\r\n  long Led_On = 500;\r\n  long Led_Time = 5000;\r\n  boolean flag = false;\r\n  String password = \"abcdefgh\";\r\n  boolean bSuccess = dll.SetLedTime(Led_On, Led_Time, flag, password, 0, 0);");
				}
			}
			pack();
			setSize(400, 300);
		} catch (Exception e) {
		    //add your error handling code here
			e.printStackTrace();
		}
	}

}
