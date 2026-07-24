package com.cpudog.u1000demo;

import java.nio.ByteBuffer;

import com.suciz.u1000.U1000Export;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.Toast;

public class ReadWriteActivity extends Activity {

	String _password;
	long _sn;
	int _mini;
	
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);
		
		setContentView(R.layout.activity_readwrite);
		

		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void OnWriteNumber(View source){
		EditText editTextAddr = (EditText)findViewById(R.id.readwrite_editText_addr);
		Integer nAddr = Integer.valueOf(editTextAddr.getText().toString());
		
		EditText editTextNum = (EditText) findViewById(R.id.readwrite_editText_number);
		Integer nNumber = Integer.valueOf(editTextNum.getText().toString());

		ByteBuffer password = ByteBuffer.wrap(_password.getBytes());
		if( U1000Export.WriteLock(this, nAddr, nNumber, password,  _sn, _mini)){
			Toast.makeText(this, 
					"写入数值成功，addr = " + nAddr.toString() + " nNumber = " + nNumber.toString(), 
					Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, "写入数值失败", Toast.LENGTH_SHORT).show();
		}
		
	}
	public void OnReadNumber(View source){
		EditText editTextAddr = (EditText)findViewById(R.id.readwrite_editText_addr);
		Integer nAddr = Integer.valueOf(editTextAddr.getText().toString());
		
		int[] nNumber = new int[1];

		ByteBuffer password = ByteBuffer.wrap(_password.getBytes());
		if( U1000Export.ReadLock(this, nAddr, nNumber, password, _sn, _mini)){
			EditText editTextNum = (EditText) findViewById(R.id.readwrite_editText_number);
			editTextNum.setText(Integer.valueOf(nNumber[0]).toString());
			Toast.makeText(this, 
					"读取数值成功，addr = " + nAddr.toString() + " nNumber = " + Integer.valueOf(nNumber[0]).toString(), 
					Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, "读取数值失败", Toast.LENGTH_SHORT).show();
		}
	}
	public void OnWriteString(View source){
		EditText editTextAddr = (EditText)findViewById(R.id.readwrite_editText_addr);
		Integer nAddr = Integer.valueOf(editTextAddr.getText().toString());
		
		EditText editTexString = (EditText) findViewById(R.id.readwrite_editText_string);
		String string = editTexString.getText().toString();
		ByteBuffer b = ByteBuffer.wrap(string.getBytes());

		ByteBuffer password = ByteBuffer.wrap(_password.getBytes());
		if( U1000Export.WriteLock(this, nAddr, b, password, _sn, _mini)){
			Toast.makeText(this, 
					"写入字符成功，addr = " + nAddr.toString() + " string = " + string, 
					Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, "写入字符失败", Toast.LENGTH_SHORT).show();
		}
	}
	public void OnReadString(View source){
		EditText editTextAddr = (EditText)findViewById(R.id.readwrite_editText_addr);
		Integer nAddr = Integer.valueOf(editTextAddr.getText().toString());
		
		ByteBuffer b = ByteBuffer.allocate(4);

		
		ByteBuffer password = ByteBuffer.wrap(_password.getBytes());
		if( U1000Export.ReadLock(this, nAddr, b, password, _sn, _mini)){
			EditText editTexString = (EditText) findViewById(R.id.readwrite_editText_string);
			String string = new String(b.array());
			editTexString.setText(string);
			Toast.makeText(this, 
					"读取字符成功，addr = " + nAddr.toString() + " string = " + string, 
					Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, "读取字符失败", Toast.LENGTH_SHORT).show();
		}	
	}

}
