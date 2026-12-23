var socket_suciz;

$(function() {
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

//次数递减
$("#button_test_limit").click(function() {
    TestLimit();
});

$("#button_set_led").click(function() {
    setLedTime();
 });

//动态密码设置或解除限时限次
$("#button_set_Limit").click(function() {
    setLimit(1);
});

//查询限制（无需密码）
$("#button_query_Limit").click(function() {
    setLimit(2);
});

/*
//设置期限
$("#button_setlock").click(function() {
    SetLock();
});

//查询剩余期限
$("#button_query_limit").click(function() {
    QueryLimit();
});

//解除期限
$("#button_cancel_limit").click(function() {
    CancelLimit();
});
*/

});

//获得页面上的文本框的值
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

function getActivePassword() {
    var Activepassword = $("#ActivePsw").val();
    return Activepassword;
}

function getSetMini() {
 //   var mini = $("#set_mini").attr("value");
 //   return mini;
      return 3;  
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
/*
//返回期限类型
function getLimitType() {
    var value = $("#div_setlimit input[type=radio]:checked").val();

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
    
function getCancelPsd() {
    var value = $("#setlock_cancel_psd").attr("value");
    return value;
}


function getLimitTime() {
    var value = $("#timepicker").datetimepicker('getDate');
    //var date = new Data(value);
    var miliseconds = Date.parse(value);
    return value / 1000;
}

function getLimitCount() {
    var value = $("#_counter").attr("value");
    return value;
}
*/

// 封装通用 JSONP AJAX 请求
function SendAjax(sJson, onSuccess, onError, retryCount) {
    retryCount = retryCount || 0; // 默认赋0

    $.ajax({
        url: 'http://127.0.0.20:17681',
        data: { json: sJson,
                charset: document.charset || document.characterSet },//使用对象传参，自动告诉后端页面编码   
        dataType: "jsonp",                             // 指定 JSONP
        jsonp: "callback",                             // 告诉服务端回调参数名
        jsonpCallback: "jsonpcallback_" + Math.random().toString(36).slice(2), // 随机回调名，避免冲突
//        jsonpCallback: "jsonpcallback",  // 固定回调名
        timeout: 1500,
        success: onSuccess,
        error: function(xhr, textStatus, errorThrown) {

            if (retryCount < 1) { //冗余设计，错误后重试一次
                console.warn("AJAX error, retrying once...:", textStatus, errorThrown);
                // 再次做同样调用，重试一次
                SendAjax(sJson, onSuccess, onError, retryCount + 1);
                return;
            }

            //错误处理，先内部处理
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            document.getElementById("status").textContent = "错误，请检查插件服务是否启动；端口、网络是否正常；跨域或其他原因导致的服务端未返回正确数据 (" + textStatus + ")";
            console.error("AJAX error:", textStatus, errorThrown);
            // 如果外部有传 onError 回调，就调用它
            if (typeof onError === 'function') {
                onError(xhr, textStatus, errorThrown);
            }
        }
    });
}

//初始化加密锁
function Initialize() {
    var sn = getSetSn();
    var oJson = { "function": "InitiateLock", "sn": sn.toString() };
    var sJson = JSON.stringify(oJson);
    SendAjax(sJson, function(oJson){
        if (oJson[0].ret) {
            document.getElementById("status").textContent = "初始化成功";
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "初始化失败：" + oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//关闭加密锁
function Terminate() {
    var sn = getSetSn();
    var oJson = { "function": "TerminateLock", "sn": sn };
    var sJson = JSON.stringify(oJson);
    SendAjax(sJson, function(oJson){
        if (oJson[0].ret) {
            document.getElementById("status").textContent = "关锁成功";
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "关锁失败：" + oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//获得机器上所有锁的SN
function getSn() {
    var oJson = { "function": "GetSn" };
    var sJson = JSON.stringify(oJson);
    SendAjax(sJson, function(oJson){
            var allSn = oJson[0].sn.join(" ");
            document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
            document.getElementById("status").textContent = oJson[0].ret ? "获取SN："+allSn : "获取SN失败：" + oJson[0].errcode;
    });
}

//测试锁功能（ShieldPC + Lock32_Function 校验）
function testLock() {
    var sn = getSetSn();
    var rand = getTestRandom();
    var keys = [getSetKey1(), getSetKey2(), getSetKey3(), getSetKey4()];
    var sJsonShield = JSON.stringify({ "function": "ShieldPC", "key": keys, "rand": rand });
    var sJsonLock = JSON.stringify({ "function": "Lock32_Function", "sn": sn, "rand": rand });

    SendAjax(sJsonShield, function(oJson){
        var shield = oJson[0].shield;
        $("#test_shield").attr({ "value": shield });

        SendAjax(sJsonLock, function(oJson){
            if (oJson[0].ret) {
                var lock = oJson[0].lock;
                $("#test_Lock").attr({ "value": lock });
                if (shield == lock) {
                    document.getElementById("status").textContent = "测试成功";
                    document.getElementById("div_Status").style.backgroundColor = "#40ff40";
                } else {
                    document.getElementById("status").textContent = "测试失败：Shield与Lock不匹配";
                    document.getElementById("div_Status").style.backgroundColor = "#ff4040";
                }
            } else {
                document.getElementById("status").textContent = "调用加密锁失败：" + oJson[0].errcode;
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            }
        });
    });
}

//写数字
function WriteNum() {
    var oJson = {
        "function": "WriteLock",
        "sn": getSetSn(),
        "addr": getRWWriteAddr(),
        "password": getSetPassword(),
        "mini": getSetMini(),
        "number": getRWWriteNum()
    };
    var sJson = JSON.stringify(oJson);
    SendAjax(sJson, function(oJson){
        document.getElementById("status").textContent = oJson[0].ret ? "写入数字成功" : "写入数字失败：" + oJson[0].errcode;
        document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
    });
}

//读数字
function ReadNum() {
    var oJson = {
        "function": "ReadLock",
        "sn": getSetSn(),
        "addr": getRWReadAddr(),
        "password": getSetPassword(),
        "mini": getSetMini()
    };
    SendAjax(JSON.stringify(oJson), function(oJson){
        if (oJson[0].ret) {
            document.getElementById("status").textContent = "读取数字成功：" + oJson[0].number;
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "读取数字失败：" + oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//写字符串
function WriteStr() {
    var oJson = {
        "function": "WriteLockS",
        "sn": getSetSn(),
        "addr": getRWWriteAddr(),
        "password": getSetPassword(),
        "mini": getSetMini(),
        "string": getRWWriteStr()
    };
    SendAjax(JSON.stringify(oJson), function(oJson){
        document.getElementById("status").textContent = oJson[0].ret ? "写入字符串成功" : "写入字符串失败：" + oJson[0].errcode;
        document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
    });
}

//读字符串
function ReadStr() {
    var oJson = {
        "function": "ReadLockS",
        "sn": getSetSn(),
        "addr": getRWReadAddr(),
        "password": getSetPassword(),
        "mini": getSetMini()
    };
    SendAjax(JSON.stringify(oJson), function(oJson){
        if (oJson[0].ret) {
            document.getElementById("status").textContent = "读取字符串：" + oJson[0].string;
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "读取失败：" + oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//写多字符
function WriteStrs() {
    var oJson = {
        "function": "WriteLockEx",
        "sn": getSetSn(),
        "addr": getRWWriteAddr(),
        "password": getSetPassword(),
        "mini": getSetMini(),
        "string": getRWWriteStrs()
    };
    SendAjax(JSON.stringify(oJson), function(oJson){
        document.getElementById("status").textContent = oJson[0].ret ? "写入字符串成功" : "写入字符串失败：" + oJson[0].errcode;
        document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
    });
}

//读多字符
function ReadStrs() {
    var oJson = {
        "function": "ReadLockEx",
        "sn": getSetSn(),
        "addr": getRWReadAddr(),
        "len": getRWReadLen(),
        "password": getSetPassword(),
        "mini": getSetMini()
    };
    SendAjax(JSON.stringify(oJson), function(oJson){
        if (oJson[0].ret) {
            document.getElementById("status").textContent = "读取成功：" + oJson[0].string;
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "读取失败：" + oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//读取时间
function ReadTime() {
    var oJson = { "function": "ReadTime", "sn": getSetSn(), "password": getSetPassword(), "mini": getSetMini() };
    SendAjax(JSON.stringify(oJson), function(oJson){
        if (oJson[0].ret) {
            var time = new Date(oJson[0].time * 1000).toLocaleString();
            setTimeRead(time);
            document.getElementById("status").textContent = "读取时钟成功：" + time;
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "读取时钟失败：" + oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//重设时间
function ResetTime() {
    var mini = getSetMini();
    var oJson = { "function": "ResetTime", "sn": getSetSn(), "password": getSetPassword(), "mini": mini};
    SendAjax(JSON.stringify(oJson), function(oJson){
        document.getElementById("status").textContent = oJson[0].ret ? "重设时间成功" : "重设时间失败：" + oJson[0].errcode;
        document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
    });
}

function ModifyPsd() {
    var oldPsd = getOldPsd();
    var newPsd = getNewPsd();
    var confirmPsd = getConfirmPsd();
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
    var oJson = { "function": "SetLock", "sn": sn, "password": oldPsd, "mini": mini, "id": 7, "newpassword": newPsd };
    SendAjax(JSON.stringify(oJson), function(oJson){
        if (oJson[0].ret) {
            document.getElementById("status").textContent = "密码修改成功！";
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "密码修改失败！";
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

/*
//-----------------------------------------------------------
// 查询加密锁期限类型与剩余值
//-----------------------------------------------------------
function QueryLimit() {
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var EnumTypes = { "LIMIT_TYPE_COUNT": 1, "LIMIT_TYPE_LENGTH": 2, "LIMIT_TYPE_QUANTUM": 3 };

    var oJsonType = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 6 };
    var sJsonType = JSON.stringify(oJsonType);

    var oJsonCount = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 0 };
    var sJsonCount = JSON.stringify(oJsonCount);

    // 第一步：查询限制类型
    SendAjax(sJsonType, function (ojson) {
        if (ojson[0].ret) {
            var type = ojson[0].type;

            // 第二步：查询限制数值
            SendAjax(sJsonCount, function (ojson2) {
                if (ojson2[0].ret) {
                    var count = ojson2[0].count;
                    var s;
                    if (type == EnumTypes.LIMIT_TYPE_COUNT)
                        s = "在本期限内剩余次数为 " + count;
                    else if (type == EnumTypes.LIMIT_TYPE_LENGTH)
                        s = "在本期限内剩余分钟为 " + count;
                    else if (type == EnumTypes.LIMIT_TYPE_QUANTUM)
                        s = "在本期限内剩余分钟为 " + count;

                    document.getElementById("status").textContent = s;
                    document.getElementById("div_Status").style.backgroundColor = "#40ff40";
                } else {
                    var sjson = JSON.stringify(ojson2[0]);
                    document.getElementById("status").textContent = sjson;
                    document.getElementById("div_Status").style.backgroundColor = "#ff4040";
                }
            }, function () {
                document.getElementById("status").textContent = "查询期限值失败";
                document.getElementById("div_Status").style.backgroundColor = "#ff4040";
            });

        } else {
            var sjson = JSON.stringify(ojson[0]);
            document.getElementById("status").textContent = sjson;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    }, function () {
        document.getElementById("status").textContent = "查询限制类型失败";
        document.getElementById("div_Status").style.backgroundColor = "#ff4040";
    });
}

//-----------------------------------------------------------
// 取消期限限制
//-----------------------------------------------------------
function CancelLimit() {
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = ();
    var cancelpsd = getCancelPsd();

    var oJson = { "function": "SetLock", "sn": sn, "password": password, "mini": mini, "id": 4, "cancelpassword": cancelpsd };
    var sJson = JSON.stringify(oJson);

    SendAjax(sJson, function (ojson) {
        document.getElementById("status").textContent = oJson[0].ret ? "取消期限成功！" : "取消期限失败：" + oJson[0].errcode;
        document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
    });
}

//-----------------------------------------------------------
// 设置限制（次数/分钟/截止时间）
//-----------------------------------------------------------
function SetLock() {
    var type = getLimitType();
    var cancelpsd = getCancelPsd();
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var uParam1, uParam2;

    if (type == 3) {
        uParam1 = Math.floor(new Date().getTime() / 1000);
        uParam2 = getLimitTime();
    } else {
        uParam1 = getLimitCount();
        uParam2 = 0;
    }

    var oJson = {
        "function": "SetLock",
        "sn": sn,
        "password": password,
        "mini": mini,
        "id": type,
        "cancelpassword": cancelpsd,
        "param1": uParam1,
        "param2": uParam2
    };
    var sJson = JSON.stringify(oJson);
    SendAjax(sJson, function (ojson) {
        document.getElementById("div_Status").style.backgroundColor = ojson[0].ret ? "#40ff40" : "#ff4040";
        document.getElementById("status").textContent = ojson[0].ret ? "设置期限成功！" : "设置期限失败";
    });
}
*/


//-----------------------------------------------------------
// 设置 LED 显示参数
//-----------------------------------------------------------
function setLedTime() {
    var ledOn = getLedOn();
    var ledTime = getLedTime();
    var flag = getLedFlag();
    var sn = getSetSn();
    var password = getSetPassword();
    var mini = getSetMini();

    var oJson = { "function": "SetLedTime", "sn": sn, "password": password, "mini": mini, "ledOn": ledOn, "ledTime": ledTime, "flag": flag };
    var sJson = JSON.stringify(oJson);

    SendAjax(sJson, function (ojson) {
        document.getElementById("div_Status").style.backgroundColor = ojson[0].ret ? "#40ff40" : "#ff4040";
        document.getElementById("status").textContent = ojson[0].ret ? "设置LED成功！" : "设置LED失败";
    });
}

function setLimit(functionflag) {
    var sn = getSetSn();
    var ActivePwd = getActivePassword();

    //设置或查询限制
    var oJson = { "function": "SetLimit", "sn": sn, "password": ActivePwd, "funflag": functionflag};
    var sJson = JSON.stringify(oJson);
    SendAjax(sJson, function(oJson){     
        if (oJson[0].ret) {
            let msg = "";
            if(functionflag==2)  //查询限制
            {
                let timeStr = "";
                var temp_time = oJson[0].time;  //限时数值
                if (temp_time === 0) {
                    timeStr = `剩余时长：${temp_time}`;               // 剩余时长为0
                } else if (temp_time === -1 || temp_time === 0xFFFFFFFF) {           
                    timeStr = `无限时：${temp_time}`;                // 无限时（-1是0xFFFFFFFF）
                } else {
                    const t = new Date(temp_time * 60 * 1000);      // 传来的数值是分钟单位，先转成秒，再转成毫秒
                    timeStr = "到期时间为：" + t.toLocaleString();    // 用本地格式输出时间
                }
                
                msg = "时限：" + timeStr + "\n" + "次限：" + oJson[0].count+ "\n";
            }
            msg += "操作成功！";
            document.getElementById("status").innerText = msg;  // 用 innerText 让 \n 生效；
            document.getElementById("div_Status").style.backgroundColor = "#40ff40";
        } else {
            document.getElementById("status").textContent = "操作失败："+oJson[0].errcode;
            document.getElementById("div_Status").style.backgroundColor = "#ff4040";
        }
    });
}

//-----------------------------------------------------------
// 使用期限计数（减少使用次数）
//-----------------------------------------------------------
function TestLimit() {
    var password = getSetPassword();
    var sn = getSetSn();
    var mini = getSetMini();
    var tag = 0;  //固定输入0

    var oJson = { "function": "Counter", "sn": sn, "password": password, "mini": mini, "tag": tag };
    var sJson = JSON.stringify(oJson);

    SendAjax(sJson, function (ojson) {
        document.getElementById("status").textContent = oJson[0].ret ? "限次递减成功！" : "限次递减失败：" + oJson[0].errcode;
        document.getElementById("div_Status").style.backgroundColor = oJson[0].ret ? "#40ff40" : "#ff4040";
    });
}