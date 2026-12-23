var socket_suciz;
var socket_suciz_lock32;
var ref;

//判断控件是否加载
function isLoadPlug_in()
{
	var oJson = { "function": ""};
    var sJson = JSON.stringify(oJson);
	
	$.ajax(
	{
		url: 'http://127.0.0.1:17681',
		data: 'json=' + sJson,
		dataType: "jsonp",
		jsonp: "callback",
		jsonpCallback: "jsonpcallback",
		cache : false,
		timeout: 1000,
		error: function()
		{
			alert("未检测到控件（提示下载）");
			window.location.href="./cdll8x.exe";//下载控件
		},
		success: function(msg)
		{
			//alert('控件加载成功');
		}
	});
}

function InitiateLock()
{
	var oJson = { "function": "InitiateLock", "sn": 0 };
    var sJson = JSON.stringify(oJson);
	
	$.ajax(
	{
		url: 'http://127.0.0.1:17681',
		data: 'json=' + sJson,
		dataType: "jsonp",
		jsonp: "callback",
		jsonpCallback: "jsonpcallback",
		cache : false,
		async: false
	}).
	done(function(ojson)
	{
		//控件加载成功
	}).
	error(function (ojson)
	{
		alert('fail');
	})
}

function getSetSn()
{
	var sn = '0';
	return sn;
}


//获取当前加密狗的sn
function GetCurSn()
{
	var oJson = { "function": "InitiateLock", "sn": 0 };
    var sJson = JSON.stringify(oJson);
	$.ajax(
	{
		url: 'http://127.0.0.1:17681',
		data: 'json=' + sJson,
		dataType: "jsonp",
		jsonp: "callback",
		jsonpCallback: "jsonpcallback",
		cache : false,
		timeout: 1000,
		success: function(ojson)
		{
			if(ojson[0].ret == true)
			{
				var oJsonLock =  { "function": "SetLock", "sn": "0", "password": "", "mini": 5, "id": 8 };
				var sJsonLock = JSON.stringify(oJsonLock);
				$.ajax(
				{
					url: 'http://127.0.0.1:17681',
					data: 'json=' + sJsonLock,
					dataType: "jsonp",
					jsonp: "callback",
					jsonpCallback: "jsonpcallback",
					cache : false,
					timeout: 1000,
					success: function(ojson)
					{
						if(ojson[0].ret == true)
						{
							var sn = ojson[0].sn;
							sendVal(sn);
						}
					}
				});
			}
		}
	});
}

function Lock32_Function(rand, sn)
{
	var sn = getSetSn();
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
		cache : false,
		async: false
	}).
	done(function(ojson)
	{
		if(ojson[0].ret == true)
		{
			var oJsonLock = { "function": "Lock32_Function", "sn": sn, "rand":  rand.toString()};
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
				sendVal(socket_suciz_lock32);
			});
		}
	});
	
	var pac=0;
	pac += 9;
}


