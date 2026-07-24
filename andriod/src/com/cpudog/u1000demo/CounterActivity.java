package com.cpudog.u1000demo;

import java.nio.ByteBuffer;

import com.suciz.u1000.U1000Export;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.CheckBox;
import android.widget.TextView;
import android.widget.Toast;

public class CounterActivity extends Activity {
	String _password;
	long _sn;
	int _mini;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);

		setContentView(R.layout.activity_counter);
		
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void onCounter(View source){
		
		ByteBuffer bbPassword = ByteBuffer.wrap(_password.getBytes());
		
		long[] res = new long[1];
		if( !U1000Export.Counter(this, bbPassword, _sn, _mini, res)){
			Toast.makeText(this, "Counter失败",  Toast.LENGTH_SHORT).show();
			return ;
		}else{
			String sMsg = "Counter成功\n";
			
			long[] nType = new long[1];
			if( !U1000Export.SetLock(this, 0, nType, 0, null, bbPassword, _sn, _mini)){
				Toast.makeText(this, "获取期限类型失败", Toast.LENGTH_SHORT).show();
				return ;
			}
			
			sMsg += "期限类型为";
			sMsg += (nType[0] == 1 )? "限次" : ((nType[0] == 2 ? "限时" : "限最终期限")) ;
			sMsg += "\n";
			sMsg += "剩余期限为" + Long.toString(res[0]);
			
			TextView textViewMsg = (TextView)findViewById(R.id.counter_textView_residual_status);
			
			textViewMsg.setText(sMsg);
		}
		
	}
}
