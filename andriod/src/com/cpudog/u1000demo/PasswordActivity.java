package com.cpudog.u1000demo;

import java.nio.ByteBuffer;

import com.suciz.u1000.U1000Export;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.Toast;

public class PasswordActivity extends Activity {

	String _password;
	long _sn;
	int _mini;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);

		setContentView(R.layout.activity_password);
		
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void OnChangePassword(View source){
		EditText editTextOrig = (EditText)findViewById(R.id.password_editText_orig);
		EditText editTextNew = (EditText)findViewById(R.id.password_editText_new);
		EditText editTextConfirm = (EditText)findViewById(R.id.password_editText_confirm);
		
		String szOrig = editTextOrig.getText().toString();
		String szNew = editTextNew.getText().toString();
		String szConfirm = editTextConfirm.getText().toString();
		
		if(0 != szNew.compareTo(szConfirm)){
			Toast.makeText(this, "确认密码输入一致", Toast.LENGTH_SHORT).show();
			return;
		}
		
		int nFunction = 7;	//修改密码
		ByteBuffer bNew = ByteBuffer.wrap(szNew.getBytes());
		ByteBuffer bOrig = ByteBuffer.wrap(szOrig.getBytes());
		if( !U1000Export.SetLock(this, 7, null, 0, bNew, bOrig, _sn, _mini)){
			Toast.makeText(this,  "修改密码失败", Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this,  "修改密码成功", Toast.LENGTH_SHORT).show();
		}	
	}
}
