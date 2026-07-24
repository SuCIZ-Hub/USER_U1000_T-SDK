var socket_suciz;
var socket_suciz_lock32;
var ref;


function Lock32_Function(rand,sn){
    var oJson_sn = { "function": "GetSn" };
    var sJson_sn = JSON.stringify(oJson_sn);

    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson_sn,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
        success: function(oJson_sn) {
		 var sJson_sn = JSON.stringify(oJson_sn[0]);
		  if (typeof(oJson_sn[0].sn) == "undefined"){
			  alert("请插入加密锁1！");
			  return ;
		 }
	sn = oJson_sn[0].sn;
//      alert ("加密key号："+sn);



    var oJson = { "function": "InitiateLock", "sn": sn.toString()};   //ajax这里传参时，如果是数值，请转换为字符串传
    var sJson = JSON.stringify(oJson);
	var sStatus;
    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
		timeout: 1000,
        success: function(ojson) {
			if(ojson[0].ret == true)
			{
				var oJsonLock = { "function": "Lock32_Function", "sn": sn.toString(), "rand": rand.toString()};   //ajax这里传参时，如果是数值，请转换为字符串传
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
					var sjson = JSON.stringify(ojson[0]);
					sStatus += sjson;
					socket_suciz_lock32 = ojson[0].lock;
//                                      alert("加密key返回值:"+socket_suciz_lock32);
					sendVal(socket_suciz_lock32);
				});
			}
        },
		error: function(ojson)
		{
			alert( "请安装插件程序.");
		}
    });
		var pac=0;
		pac += 9;
	
        },
		error: function(oJson_sn)
		{
			alert( "获取设备号失败");
		}
    });
	
	
	
	
}


