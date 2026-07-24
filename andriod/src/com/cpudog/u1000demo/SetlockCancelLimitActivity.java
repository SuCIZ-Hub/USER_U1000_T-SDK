package com.cpudog.u1000demo;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.util.Log;
import android.view.View;
import android.widget.EditText;
import android.widget.Toast;

import com.suciz.u1000.U1000Export;

import java.nio.ByteBuffer;

public class SetlockCancelLimitActivity extends Activity {

    String _password;
    long _sn;
    int _mini;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // TODO Auto-generated method stub
        super.onCreate(savedInstanceState);

        setContentView(R.layout.activity_setlock_cancel_limit);

        Intent intent = getIntent();
        _password = intent.getStringExtra(MainActivity.SET_PASSWORD);
        _sn = intent.getLongExtra(MainActivity.SET_SN, 0);
        _mini = intent.getIntExtra(MainActivity.SET_MINI, 0);
    }

    public void onCancelLimit(View source) {
        EditText editTextLimitPassword = (EditText) findViewById(R.id.setlock_cancellimit_editText_password);
        EditText editTextLimit = (EditText) findViewById(R.id.setlock_cancellimit_editText_limit);

        String szLimitPassword = editTextLimitPassword.getText().toString();
        ByteBuffer bbLimitPassword = ByteBuffer.wrap(szLimitPassword.getBytes());
        long limit = Long.valueOf(editTextLimit.getText().toString());

        ByteBuffer bbPassowrd = ByteBuffer.wrap(_password.getBytes());

        int nFunction = 4; //解除期限

        Log.e("11111111", "" + limit);

        if (!U1000Export.SetLock(this, nFunction, null, limit, bbLimitPassword, bbPassowrd, _sn, _mini)) {
            Toast.makeText(this, "解除期限失败", Toast.LENGTH_SHORT).show();
        } else {
            Toast.makeText(this, "解除期限成功", Toast.LENGTH_SHORT).show();
        }
    }
}
