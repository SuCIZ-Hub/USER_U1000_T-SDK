package com.cpudog.u1000demo;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.Toast;

import com.suciz.u1000.U1000Export;
import com.suciz.u1000.shil;

public class TestActivity extends Activity {

	String _password;
	long _sn;
	int _mini;
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);

		setContentView(R.layout.activity_test);
		
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
	}
	
	public void OnTest(View source){

		Integer rand= (int)( 0x7FFFFFFF *(Math.random() * 2 - 1));
		
		EditText editTextRand = (EditText)findViewById(R.id.test_editText_rand);
		editTextRand.setText(rand.toString());

		int[] lock = new int[1];
		if(!U1000Export.Lock32_Function(this, rand, lock, _sn)){
			Toast.makeText(this, "lock32_function failed", Toast.LENGTH_LONG);
			return;
		}
		
		int nRand = (int)rand;
		EditText editTextKey1 = (EditText)findViewById(R.id.test_editText_key1);
		EditText editTextKey2 = (EditText)findViewById(R.id.test_editText_key2);
		EditText editTextKey3 = (EditText)findViewById(R.id.test_editText_key3);
		EditText editTextKey4 = (EditText)findViewById(R.id.test_editText_key4);
		int key1 = Integer.valueOf(editTextKey1.getText().toString());
		int key2 = Integer.valueOf(editTextKey2.getText().toString());
		int key3 = Integer.valueOf(editTextKey3.getText().toString());
		int key4 = Integer.valueOf(editTextKey4.getText().toString());

		int shield = new shil().shiled(nRand, key1, key2, key3, key4);
		
		if(shield == lock[0]){
			
			Toast.makeText(this, 
					"succeed,  shield == lock[0] == " + Integer.valueOf(shield).toString(), 
					Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, 
					"failed, shield = " + Integer.valueOf(shield).toString() +
					" lock[0] = " + Long.valueOf(lock[0]).toString(),
					Toast.LENGTH_SHORT).show();
		}
		

		EditText editTextLock = (EditText)findViewById(R.id.test_editText_lock);
		editTextLock.setText(Integer.valueOf(lock[0]).toString());
		
		EditText editTextShield = (EditText)findViewById(R.id.test_editText_shield);
		editTextShield.setText(Integer.valueOf(shield).toString());
		
	}

}
