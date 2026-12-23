function isLoadPlug_in() {
    var oJson = { "function": "" };
    var sJson = JSON.stringify(oJson);

    $.ajax(
    {
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        cache: false,
        timeout: 1000,
        error: function () {
            alert("未检测到控件（提示下载）");
            window.location.href = "./cdll8x.exe";//下载控件
        },
        success: function (msg) {
            //alert('控件加载成功');
        }
    });
}
isLoadPlug_in();
$(function () {
    $.get("getRandom/" + new Date(),
        function (data, textStatus) {
            $("#rand").val(data);
        }
    )
});

var validate = false;   //是否已经得到加密锁返回值，启动页面时，默认为false;

function Lock32_Function(rand, sn) {
    var sn = 0; //默认第一把锁
    var oJson = { "function": "InitiateLock", "sn": sn };
    var sJson = JSON.stringify(oJson);

    var sStatus;
    $.ajax(
    {
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
    }).
    done(function (ojson) {
        if (ojson[0].ret == true) {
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
            done(function (ojson) {
                var sjson = JSON.stringify(ojson[0]);
                sStatus += sjson;
                socket_suciz_lock32 = ojson[0].lock;

                ////ajax得到加密锁返回值后，设置validate,并模拟一次点击
                //当再次进入sub()时，由validate已被设置，会把表单提交到服务器
                validate = true;
                document.getElementById("id_randlock32").value = socket_suciz_lock32;
                document.getElementById("btn_login").click();
            }).error(function (err) {
                alert(err.data);
            });
        }
    }).error(function (err) {
        alert(err.data);
    });
}


var username;
var password;
function sub() {
    if (validate) {
        //如果validate为真，表示已经获取加密锁信息，可以提交到服务器；
        return true;
    } else {
        //点击登录时，如果validate为false,表示需要获取加密锁信息
        Lock32_Function(document.getElementById("rand").value, 0);
        return false;
    }

}