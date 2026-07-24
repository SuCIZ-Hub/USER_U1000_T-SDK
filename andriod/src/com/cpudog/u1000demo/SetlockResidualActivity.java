package com.cpudog.u1000demo;

import java.nio.ByteBuffer;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.TextView;
import android.widget.Toast;

import com.suciz.u1000.U1000Export;

public class SetlockResidualActivity extends Activity {
	String _password;
	long _sn;
	int _mini;
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);
		
		setContentView(R.layout.activity_setlock_residual);
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void onResidual(View source){
		ByteBuffer bbPsd = ByteBuffer.wrap(_password.getBytes());
		
		int nFunction = 6;	//功能号，期限类型
		long[] nType = new long[1];
		
		if(!U1000Export.SetLock(this, nFunction, nType, 0, null, bbPsd, _sn, _mini)){
			Toast.makeText(this, "返回期限类型失败", Toast.LENGTH_SHORT).show();
			return ;
		}
		
		nFunction = 0;
		long[] nResidual = new long[1];
		if(!U1000Export.SetLock(this, nFunction, nResidual, 0, null, bbPsd, _sn, _mini)){
			Toast.makeText(this, "返回剩余期限失败", Toast.LENGTH_SHORT).show();
			return ;
		}

		String sMsg = "期限类型为";
		sMsg += (nType[0] == 1 )? "限次" : ((nType[0] == 2 ? "限时" : "限最终期限")) ;
		sMsg += "\n";
		sMsg += "剩余期限为" + Long.toString(nResidual[0]);
		
		TextView textViewResidual = (TextView)findViewById(R.id.setlock_checklimit_textView_residual_status);
		textViewResidual.setText(sMsg);
	}
}
