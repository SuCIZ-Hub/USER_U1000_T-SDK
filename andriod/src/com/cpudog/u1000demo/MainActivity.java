package com.cpudog.u1000demo;

import android.app.Activity;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.os.Bundle;
import android.os.IBinder;
import android.view.Menu;
import android.view.View;
import android.widget.EditText;

import com.suciz.u1000.U1000Service;
import com.suciz.u1000.U1000Service.U1000Binder;

public class MainActivity extends Activity {

    static final String SET_PASSWORD = "SET_PASSWORD";
    static final String SET_SN = "SET_SN";
    static final String SET_MINI = "SET_MINI";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);


        getApplicationContext().bindService(
                new Intent(this, U1000Service.class), serviceConnection,
                Context.BIND_AUTO_CREATE);
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();

        getApplicationContext().unbindService(serviceConnection);
    }

    private ServiceConnection serviceConnection = new ServiceConnection() {
        public void onServiceConnected(ComponentName className, IBinder binder) {
            U1000Binder u1000Binder = (U1000Binder) binder;
            if (u1000Binder != null) {
                //		u1000Service = u1000Binder.getService();
            }
        }

        public void onServiceDisconnected(ComponentName className) {
            //	u1000Service = null;
        }
    };

    @Override
    public boolean onCreateOptionsMenu(Menu menu) {
        // Inflate the menu; this adds items to the action bar if it is present.
        getMenuInflater().inflate(R.menu.main, menu);
        return true;
    }


    public void onTest(View source) {

        Intent intent = new Intent(this, TestActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnReadWrite(View source) {
        Intent intent = new Intent(this, ReadWriteActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnTime(View source) {
        Intent intent = new Intent(this, TimeActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnPassword(View source) {
        Intent intent = new Intent(this, PasswordActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnCancelLimit(View source) {
        Intent intent = new Intent(this, SetlockCancelLimitActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnSetCount(View source) {
        Intent intent = new Intent(this, SetlockCountActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnSetMinute(View source) {
        Intent intent = new Intent(this, SetlockMinuteActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnResidual(View source) {
        Intent intent = new Intent(this, SetlockResidualActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnSetTime(View source) {
        Intent intent = new Intent(this, SetlockTimeActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

    public void OnCounter(View source) {
        Intent intent = new Intent(this, CounterActivity.class);

        EditText editTextPassword = (EditText) findViewById(R.id.main_editText_password);
        EditText editTextSn = (EditText) findViewById(R.id.main_editText_sn);
        EditText editTextMini = (EditText) findViewById(R.id.main_editText_mini);
        String password = editTextPassword.getText().toString();
        long sn = Long.valueOf(editTextSn.getText().toString());
        int mini = Integer.valueOf(editTextMini.getText().toString());
        intent.putExtra(SET_PASSWORD, password);
        intent.putExtra(SET_SN, sn);
        intent.putExtra(SET_MINI, mini);

        startActivity(intent);
    }

}
