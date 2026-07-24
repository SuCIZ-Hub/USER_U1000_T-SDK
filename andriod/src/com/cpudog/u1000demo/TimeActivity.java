package com.cpudog.u1000demo;

import java.nio.ByteBuffer;
import java.util.Date;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.Toast;

import com.suciz.u1000.U1000Export;

public class TimeActivity extends Activity {

	String _password;
	long _sn;
	int _mini;
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);
		
		setContentView(R.layout.activity_time);
		
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void OnReadTime(View source){

		ByteBuffer bPsd = ByteBuffer.wrap(_password.getBytes());
		
		long[] time = new long[1];
		if(!U1000Export.ReadTime(this, time, bPsd, _sn, _mini)){
			Toast.makeText(this, "∂¡ ±º‰ ß∞‹", Toast.LENGTH_SHORT).show();
		}else{

			Date d = new Date(time[0]);
	
			EditText editTextTime = (EditText)findViewById(R.id.time_editText_current);
			
			editTextTime.setText(d.toLocaleString());
		}
	}

}
