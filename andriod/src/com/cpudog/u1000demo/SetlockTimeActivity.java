package com.cpudog.u1000demo;

import java.nio.ByteBuffer;
import java.util.Calendar;
import com.suciz.u1000.U1000Export;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.DatePicker;
import android.widget.DatePicker.OnDateChangedListener;
import android.widget.EditText;
import android.widget.TimePicker;
import android.widget.TimePicker.OnTimeChangedListener;
import android.widget.Toast;

public class SetlockTimeActivity extends Activity {
	String _password;
	long _sn;
	int _mini;
	
    private int year;  
    private int month;  
    private int day;  
    private int hour;  
    private int minute;  
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		// TODO Auto-generated method stub
		super.onCreate(savedInstanceState);
		
		setContentView(R.layout.activity_setlock_time);
		Intent intent = getIntent();
		_password = intent.getStringExtra(MainActivity.SET_PASSWORD);
		_sn = intent.getLongExtra(MainActivity.SET_SN, 0);
		_mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
		
		DatePicker datapicker = (DatePicker) findViewById(R.id.setlock_setlimit_datePicker);  
	    TimePicker timepicker = (TimePicker) findViewById(R.id.setlock_setlimit_timePicker);  
	    Calendar c =Calendar.getInstance();  
	    year =c.get(Calendar.YEAR);  
	    month=c.get(Calendar.MONTH);  
	    day=c.get(Calendar.DAY_OF_MONTH);  
	    hour = c.get(Calendar.HOUR);  
	    minute =c.get(Calendar.MINUTE);  
	    
	    datapicker.init(year, month, day, new OnDateChangedListener() {  
            
            @Override  
            public void onDateChanged(DatePicker view, int year, int monthOfYear,  
                    int dayOfMonth) {  
            	SetlockTimeActivity.this.year=year;  
            	SetlockTimeActivity.this.month=monthOfYear;  
            	SetlockTimeActivity.this.day=dayOfMonth;  
             }  
        });  
        timepicker.setOnTimeChangedListener(new OnTimeChangedListener() {  
              
            @Override  
            public void onTimeChanged(TimePicker view, int hourOfDay, int minute) {  
                // TODO Auto-generated method stub  
            	SetlockTimeActivity.this.hour=hourOfDay;  
            	SetlockTimeActivity.this.minute=minute;  
            }  
        });  
	}
	
	public void onSetTime(View source){
		
		Calendar c = Calendar.getInstance();
		
		long tStart = c.getTimeInMillis();

		c.clear();
		c.set(year, month, day, hour, minute);
		long tEnd = c.getTimeInMillis();
	
		EditText editTextPassword = (EditText)findViewById(R.id.setlock_setlimit_editText_password);
		String limitPassword = editTextPassword.getText().toString();
		ByteBuffer bbLimit = ByteBuffer.wrap(limitPassword.getBytes());
		ByteBuffer bbPsd = ByteBuffer.wrap(_password.getBytes());
		
		//功能号是1
		int nFunction = 3;	//设置期限，分钟数

		long[] start = new long[1];
		start[0] = tStart;
		if(!U1000Export.SetLock(this, nFunction, start, tEnd, bbLimit, bbPsd, _sn, _mini)){
			Toast.makeText(this, "期限设置失败",  Toast.LENGTH_SHORT).show();
		}else{
			Toast.makeText(this, "期限设置成功", Toast.LENGTH_SHORT).show();
		}
	}
}
