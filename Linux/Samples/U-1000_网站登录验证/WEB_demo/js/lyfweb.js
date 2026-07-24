var socket_suciz;

$(function() {

    $("#button_isOK").click(function() {
        isOK();
    });
    //初始化
    $("#button_init").click(function() {
        Initialize();
    });

    $("#button_uninit").click(function() {
        Terminate();
    });

    //获得当前机器上的sn;
    $("#button_getsn").click(function() {
        getSn();
    });

    //测试lock32function
    $("#button_test_Lock").click(function() {
        testLock();
    });

    //测试读写
    //测试写数值
    $("#button_write_num").click(function() {
        WriteNum();
    });
    //测试读数值
    $("#button_read_num").click(function() {
        ReadNum();
    });

    //测试单地址写字符串
    $("#button_write_str").click(function() {
        WriteStr();
    });
    //测试单地址读字符串
    $("#button_read_str").click(function() {
        ReadStr();
    });
    //测试写字符串
    $("#button_write_strs").click(function() {
        WriteStrs();
    });
    //测试读字符串
    $("#button_read_strs").click(function() {
        ReadStrs();
    });

    //读取时间
    $("#button_read_time").click(function() {
        ReadTime();
    });

    //重设时间
    $("#button_reset_time").click(function() {
        ResetTime();
    });

    //修改密码
    $("#button_modfy_psd").click(function() {
        ModifyPsd();
    });

    //查询剩余期限
    $("#button_query_limit").click(function() {
        QueryLimit();
    });

    //解除期限
    $("#button_cancel_limit").click(function() {
        CancelLimit();
    });

    //测试期限
    $("#button_test_limit").click(function() {
        TestLimit();
    });

    //设置期限
    $("#button_setlock").click(function() {
        SetLock();
    });

    $("#button_getcurrensn").click(function() {
        getCurrentSn();
    });

    $("#button_getSerial_0").click(function() {
        getMac();
    });

    $("#button_getSerial_1").click(function() {
        getVolumnSerial();
    });

    $("#button_getSerial_2").click(function() {
        getHardDiskSerial();
    });

    $("#button_set_led").click(function() {
        setLedTime();
    });
});


//测试时alert用
function msg(s) {
    alert(s);
}

//显示信息
function show(s) {
    document.getElementById("status").innerHTML = s;
    msg(s);
}

//获得页面上的文本框的值
//获得页面上设置的sn的值,指定要操作的锁的sn
function getSetSn() {
    //var sn = document.getElementById('set_sn').value;
    var sn = $("#set_sn").attr("value");
    return sn;
}

function setSetSn(sn) {
    $("#set_sn").attr({ "value": sn });
}

function getSetPassword() {
    var password = $("#set_password").attr("value");
    return password;
}

function getSetMini() {
    var mini = $("#set_mini").attr("value");
    return mini;
}

function getSetKey1() {
    var key1 = $("#set_key1").attr("value");
    return key1;
}
function getSetKey2() {
    var key2 = $("#set_key2").attr("value");
    return key2;
}
function getSetKey3() {
    var key3 = $("#set_key3").attr("value");
    return key3;
}
function getSetKey4() {
    var key4 = $("#set_key4").attr("value");
    return key4;
}

function getTestRandom() {
    if (document.getElementById("test_chk_rand").checked == true) {
        rand = Math.random() * 2 - 1; //得到-1 到+1的随机数
        rand = Math.ceil(0x7FFFFFFF * rand);
        document.getElementById("test_rand").value = rand;
    }

    var random = document.getElementById("test_rand").value;
    return random;
}

function setTestShield(shield) {
    $("#test_shield").attr({ "value": shield });
}

function setTestLock(lock) {
    $("#test_Lock").attr({ "value": lock });
}

function getRWReadAddr() {
    var value = $("#rw_read_addr").attr("value");
    return value;
}

function getRWReadLen() {
    var value = $("#rw_read_len").attr("value");
    return value;
}

function getRWWriteAddr() {
    var value = $("#rw_write_addr").attr("value");
    return value;
}

function getRWWriteNum() {
    var value = $("#rw_write_num").attr("value");
    return value;
}

function getRWWriteStr() {
    var value = $("#rw_write_str").attr("value");
    return value;
}

function getRWWriteStrs() {
    var value = $("#rw_write_strs").attr("value");
    return value;
}

function setTimeRead(time) {
    $("#time_read").attr({ "value": time });
}

function getOldPsd() {
    var value = $("#Mod_old_psd").attr("value");
    return value;
}

function getNewPsd() {
    var value = $("#Mod_new_psd").attr("value");
    return value;
}

function getConfirmPsd() {
    var value = $("#Mod_confirm_psd").attr("value");
    return value;
}

function getCancelPsd() {
    var value = $("#setlock_cancel_psd").attr("value");
    return value;
}

function getLimitTag() {
    var bChecked = $("#setlock_chk_tag").attr("checked");
    if (bChecked) {
        return 1;
    }
    return 0;
}

function getLedOn() {
    var ledOn = $("#setled_led_on").attr("value");
    return ledOn;
}

function getLedTime() {
    var ledTime = $("#setled_led_time").attr("value");
    return ledTime;
}

function getLedFlag() {
    var ledFlag = $("#setled_chk_flag").attr("checked");
    if (ledFlag) {
        return 1;
    }
    return 0;
}

//返回期限类型
function getLimitType() {
    var value = $("#div_setlimit > input:checked").attr("value");
    if (value == "LIMIT_COUNT") {
        return 1;
    }
    if (value == "LIMIT_TIME") {
        return 2;
    }
    if (value == "LIMIT_QUANTUM") {
        return 3;
    }
    return 1;
}

function getLimitTime() {
    var value = $("#timepicker").datetimepicker('getDate');
    //var date = new Data(value);
    var miliseconds = Date.parse(value);
    return value / 1000;
}

function getLimitCount() {
    var value = $("#setlock_counter").attr("value");
    return value;
}

function isOK() {
    Initialize();
}
//绑定到Initialize按钮
function Initialize() {
    var sn = getSetSn();

    var oJson = { "function": "InitiateLock", "sn": sn };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
		timeout: 4000,
        success: function(ojson) {
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        },
		error: function(ojson)
		{
			document.getElementById("div_Status").style.backgroundColor = "#ff4040";
			document.getElementById("status").textContent = "未安装";
		}
    });
    
}
//


function Terminate() {
   	var sn = getSetSn();
    var oJson = { "function": "InitiateLock", "sn": sn };
    var sJson = JSON.stringify(oJson);

	var sStatus;
    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
		timeout: 4000,
        success: function(ojson) {
			if(ojson[0].ret == true)
			{
				alert( "11111111111111.");
				var oJsonLock = { "function": "Lock32_Function", "sn": sn, "rand": rand };
				var sJsonLock = JSON.stringify(oJsonLock);
				$.ajax(
				{
					url: 'http://127.0.0.1:17681',
					data: 'json=' + sJsonLock,
					dataType: "jsonp",
					jsonp: "callback",
					jsonpCallback: "jsonpcallback"
				}).
				done(function(ojson)
				{
				   alert( "success.");
				});
			}
        },
		error: function(ojson)
		{
			alert( "请安装插件程序.");
		}
    });
}
//
/*
function Terminate() {
    var sn = getSetSn();

    var oJson = { "function": "TerminateLock", "sn": sn };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}
*/


//获得机器上所有锁的sn
function getSn() {
    var oJson = { "function": "GetSn" };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;



            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";

                for (var i = 0; i < ojson[0].sn.length; i++) {
                    sjson += ojson[0].sn[i];
                    sjson += " ";
                }

                alert(sjson);
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function testLock() {
    var sn = getSetSn();
    var rand = getTestRandom();
    var key1 = getSetKey1();
    var key2 = getSetKey2();
    var key3 = getSetKey3();
    var key4 = getSetKey4();

    var oJsonShield = { "function": "ShieldPC", "key": [key1, key2, key3, key4], "rand": rand };
    var sJsonShield = JSON.stringify(oJsonShield);


    var oJsonLock = { "function": "Lock32_Function", "sn": sn, "rand": rand };
    var sJsonLock = JSON.stringify(oJsonLock);
    
    var sStatus;

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJsonShield,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback"
    }).done(function(ojson) {
        var sjson = JSON.stringify(ojson[0]);
        shield = ojson[0].shield;
        $("#test_shield").attr({ "value": shield });

        $.ajax({
            url: 'http://127.0.0.1:17681',
            data: 'json=' + sJsonLock,
            dataType: "jsonp",
            jsonp: "callback",
            jsonpCallback: "jsonpcallback"
        }).done(function(ojson) {
            var sjson = JSON.stringify(ojson[0]);
            sStatus += sjson;
            lock = ojson[0].lock;
            $("#test_Lock").attr({ "value": lock });

        }).done(function() {
            var lock = $("#test_Lock").attr("value");
            var shield = $("#test_shield").attr("value");

            if (shield == lock) {
                document.getElementById("status").textContent = "测试成功";
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = "测试失败";
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        });
    });
}

function WriteNum() {
    var num = getRWWriteNum();
    var addr = getRWWriteAddr();
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();
    var s;

    var oJson = { "function": "WriteLock", "sn": sn, "addr": addr, "password": password, "mini": mini, "number": num };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {
        
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function ReadNum() {
    var addr = getRWReadAddr();
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();

    var oJson = { "function": "ReadLock", "sn": sn, "addr": addr, "password": password, "mini": mini };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function WriteStr() {

    var addr = getRWWriteAddr();
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var str = getRWWriteStr();
    var s;

    //最多写入四个ascii字符

  //  var oJson = { "function": "WriteLockS", "sn": sn, "addr": addr, "password": password, "mini": mini, "string": str };
var oJson = { "function": "WriteLockEx", "sn": sn, "addr": addr, "password": password, "mini": mini, "string": str };

    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}
function ReadStr() {
    var addr = getRWReadAddr();

	 var len = getRWReadLen();

    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();

   // var oJson = { "function": "ReadLockS", "sn": sn, "addr": addr, "password": password, "mini": mini };

	   //读addr开始处的字符串，最长读len个ascii字符
    var oJson = { "function": "ReadLockEx", "sn": sn, "addr": addr, "len": len, "password": password, "mini": mini };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function WriteStrs() {
    var addr = getRWWriteAddr();
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var strs = getRWWriteStrs();
    var s;
    
    //写入strs所有字符
    var oJson = { "function": "WriteLockEx", "sn": sn, "addr": addr, "password": password, "mini": mini, "string": strs };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}
function ReadStrs() {
    var addr = getRWReadAddr();
    var len = getRWReadLen();
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();
    var s;

    //读addr开始处的字符串，最长读len个ascii字符
    var oJson = { "function": "ReadLockEx", "sn": sn, "addr": addr, "len": len, "password": password, "mini": mini };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function ReadTime() {
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();

    //读addr开始处的字符串，最长读len个ascii字符
    var oJson = { "function": "ReadTime", "sn": sn, "password": password, "mini": mini };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {


            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {

                var t = new Date(1000 * ojson[0].time);
                var time = t.toLocaleString();

                setTimeRead(time);

                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function ResetTime() {
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();
    
    //重设时间
    var oJson = { "function": "ResetTime", "sn": sn, "password": password, "mini": mini };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function ModifyPsd() {
    var oldPsd = getOldPsd();
    var newPsd = getNewPsd();
    var confirmPsd = getConfirmPsd();
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var s;

    if (oldPsd.length == 0) {
        s = "请输入旧密码";
        show(s);
        return;
    }

    if (newPsd.length == 0) {
        s = "请输入新密码";
        show(s);
        return;
    }

    if (confirmPsd.length == 0) {
        s = "请确认新密码";
        show(s);
        return;
    }

    if (newPsd != confirmPsd) {
        s = "新密码输入不一致";
        show(s);
        return;
    }

    //修改密码，id,表示功能号7
 //   var oJson = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 7, "newpassword": newPsd };

       var oJson = { "function": "SetLock", "sn": sn, "password": oldPsd, "mini": mini, "id": 7, "newpassword": newPsd };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function QueryLimit() {
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    
    var type; //查询到的限制类型
    var count; //查询到的剩余期限
    //var EnumObj = new Object();	//模拟一个枚举量，表示限制类型
    //EnumObj.type = {LIMIT_TYPE_COUNT:1,LIMIT_TYPE_LENGTH:2,LIMIT_TYPE_QUANTUM,3};
    var EnumTypes = { "LIMIT_TYPE_COUNT": 1, "LIMIT_TYPE_LENGTH": 2, "LIMIT_TYPE_QUANTUM": 3 };


    //查询期限类型，id,表示功能号6
    var oJsonType = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 6 };
    var sJsonType = JSON.stringify(oJsonType);

    //查询期限值，id,表示功能号0
    var oJsonCount = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 0 };
    var sJsonCount = JSON.stringify(oJsonCount);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJsonType,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback"
    }).done(function(ojson) {

        if (ojson[0].ret) {

            type = ojson[0].type;

            $.ajax({
                url: 'http://127.0.0.1:17681',
                data: 'json=' + sJsonCount,
                dataType: "jsonp",
                jsonp: "callback",
                jsonpCallback: "jsonpcallback"
            }).done(function(ojson) {

                if (ojson[0].ret) {

                    count = ojson[0].count;

                    var s;
                    if (type == EnumTypes.LIMIT_TYPE_COUNT) {
                        s = "在本期限内剩余次数为";
                        s += count;
                    }
                    if (type == EnumTypes.LIMIT_TYPE_LENGTH) {
                        s = "在本期限内剩余分钟为";
                        s += count;
                    }

                    if (type == EnumTypes.LIMIT_TYPE_QUANTUM) {
                        s = "在本期限内剩余分钟为";
                        s += count;
                    }

                    document.getElementById("status").textContent = s;
                    document.getElementById("div_Status").style.backgroundColor = "#40ff40";

                } else {
                    var sjson = JSON.stringify(ojson[0]);
                    document.getElementById("status").textContent = sjson;
                    document.getElementById("div_Status").style.backgroundColor = "#ff4040";
                }
            });

        } else {
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

function CancelLimit() {
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var cancelpsd = getCancelPsd();

    //取消期限，id,表示功能号4
    var oJson = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 4, "cancelpassword": cancelpsd };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function TestLimit() {
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var tag = getLimitTag();

    //使用期限
    var oJson = { "function": "Counter", "sn": sn, "password": password, "mini": mini, "tag": tag };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);

            if (ojson[0].ret) {
                sjson += " ";
                sjson += "剩余期限:";
                sjson += ojson[0].count;

                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function SetLock() {
    var type = getLimitType();
    var uParam1; //对应参数2
    var uParam2; //对应对数3
    var cancelpsd = getCancelPsd(); //期限密码
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var s;

    if (type == 3)	//限最终时间
    {
        uParam1 = new Date().getTime();
        uParam1 /= 1000;    //转换为秒数
        uParam2 = getLimitTime();
    } else {
        uParam1 = getLimitCount();
        uParam2 = 0;
    }

    //参数1，设置的期限类型type，1：限次;	2：限时;	3：设置开始和结束时间
    //参数2，当type == 1时，要设置期限的次数
    //		 当type == 2时，要设置期限的分钟数
    //		 当type == 3时，设置开始时间

    //参数3，当type == 1 || type == 2 时，忽略
    //		 当type == 3时，设置结束时间
    //参数4，设置期限密码，可以在到期时用来解除期限
    //参数5，管理密码或动态密码 password;
    //参数6，sn;
    //参数7，mini;


    //取消期限，id,表示功能号，即type值1,2,3
    var oJson = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": type, "cancelpassword": cancelpsd, "param1": uParam1, "param2": uParam2 };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {
        
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;

            if (ojson[0].ret) {
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

//当机器上只有一把锁时，返回输入sn为0时得到的sn;
function getCurrentSn() {
    var password = getSetPassword();
    var mini = getSetMini();
    //参数1，功能号8,返回序列号
    //参数2,3,4忽略

    //获取sn，id,表示功能号8
    //sn参数为0，表示找到的第一把锁，也可以不写
    var oJson = { "function": "SetLock", "sn": 0, "password": password, "mini": mini, "id": 8 };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);

            if (ojson[0].ret) {
                setSetSn(ojson[0].sn);
                document.getElementById("status").textContent = ojson[0].sn;
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function getMac() {

    //获取MAC，id,表示功能号0
    var oJson = { "function": "GetSerial", "id": 0 };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);

            if (ojson[0].ret) {
                var sMac = "";
                for (var i = 0; i < ojson[0].mac.length; i++) {
                    sMac += ojson[0].mac[i];
sMac +="-";
                }
                document.getElementById("status").textContent = sMac;
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}


function getVolumnSerial() {
    //获取C盘卷标，id,表示功能号1
    var oJson = { "function": "GetSerial", "id": 1 };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);

            if (ojson[0].ret) {
                document.getElementById("status").textContent = ojson[0].volume;
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}


function getHardDiskSerial() {
    //获取硬盘序列号，id,表示功能号2
    var oJson = { "function": "GetSerial", "id": 2 };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);

            if (ojson[0].ret) {
                document.getElementById("status").textContent = ojson[0].harddisksn;
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}

function setLedTime() {
    var ledOn = getLedOn();
    var ledTime = getLedTime();
    var flag = getLedFlag();
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();

    //设置led
    var oJson = { "function": "SetLedTime", "sn": sn, "password": password, "mini": mini, "ledOn": ledOn, "ledTime": ledTime, "flag": flag };
    var sJson = JSON.stringify(oJson);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(ojson) {

            var sjson = JSON.stringify(ojson[0]);

            if (ojson[0].ret) {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#40ff40";
            } else {
                document.getElementById("status").textContent = sjson;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        }
    });
}
