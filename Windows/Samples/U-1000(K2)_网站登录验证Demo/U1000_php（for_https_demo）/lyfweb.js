var socket_suciz;
var socket_suciz_lock32;
var ref;

function getSetSn()
{
    var sn = '0';
    return sn;
}

function Lock32_Function(rand, sn){
    var sn = getSetSn();
    var oJson = { "function": "InitiateLock", "sn": sn};
    var sJson = JSON.stringify(oJson);

    var sStatus;
    $.ajax({
        url: 'https://web.suciz.com:17666',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
		timeout: 5000,
        success: function(ojson) {
			if(ojson[0].ret == true)
			{
				var oJsonLock = { "function": "Lock32_Function", "sn": sn, "rand": rand.toString()};
				var sJsonLock = JSON.stringify(oJsonLock);
				$.ajax(
				{
					url: 'https://web.suciz.com:17666',
					data: 'json=' + sJsonLock,
					dataType: "jsonp",
					jsonp: "callback",
					jsonpCallback: "jsonpcallback"
				}).
				done(function(ojson)
				{
					var sjson = JSON.stringify(ojson[0]);
					sStatus += sjson;
					socket_suciz_lock32 = ojson[0].lock;
					sendVal(socket_suciz_lock32);
				});
			}
        },
		error: function(ojson)
		{
			alert( "请安装插件程序。");
		}
    });
	var pac=0;
	pac += 9;
}


