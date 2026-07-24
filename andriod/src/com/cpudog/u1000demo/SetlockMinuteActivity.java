package com.cpudog.u1000demo;

import java.nio.ByteBuffer;

import com.suciz.u1000.U1000Export;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.Toast;

public class SetlockMinuteActivity extends Activity {
	String _password;
	long _sn;
	int _mini;
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);
		
		setContentView(R.layout.activity_setlock_minute);
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void onSetMinute(View source){

		EditText editTextminute = (EditText)findViewById(R.id.setlock_setlimit_editText_minute);
		EditText editTextPassword = (EditText)findViewById(R.id.setlock_setlimit_editText_password);

		Long limitminute = Long.valueOf(editTextminute.getText().toString());
		String limitPassword = editTextPassword.getText().toString();
		
		ByteBuffer bbLimit = ByteBuffer.wrap(limitPassword.getBytes());
		ByteBuffer bbPsd = ByteBuffer.wrap(_password.getBytes());
		
		long[] minute = new long[1];
		minute[0] = limitminute;
		
		//功能号是1
		int nFunction = 2;	//设置期限，分钟数
		
		//第二个参数填期望的期限，需要转换成long[]才能用
		//第四个参数填期限密码
		if(!U1000Export.SetLock(this, nFunction, minute, 0, bbLimit, bbPsd, _sn, _mini)){
			Toast.makeText(this, "期限设置失败",  Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, "期限设置成功", Toast.LENGTH_SHORT).show();
		}
	}
}
