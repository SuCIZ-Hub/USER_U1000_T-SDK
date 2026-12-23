function getSn() {
    return new Promise((resolve, reject) => {
        var oJson = { "function": "GetSn" };
        var sJson = JSON.stringify(oJson);
        $.ajax({
            url: 'http://127.0.0.1:17681',
            data: 'json=' + sJson,
            dataType: "jsonp",
            jsonp: "callback",
            jsonpCallback: "jsonpcallback",
            timeout: 1000,
            success: function (ojson) {
                if (ojson[0].ret) {
//                  var AllSn = "";
//                    for (var i = 0; i < ojson[0].sn.length; i++) {
//                     AllSn += ojson[0].sn[i];
//                     AllSn += " ";
//                    }
                    resolve(ojson[0].sn[0]); // 成功时返回获得的第一个sn
                } else {
                    reject(new Error("SN retrieval failed"));
                }
            },
            error: function (xhr, textStatus, errorThrown) {
                reject(new Error(`Web request error in getSn: ${textStatus} - ${errorThrown}`));
            }
        });
    });
}

async function Initialize(sn) {
    var oJson = { "function": "InitiateLock", "sn": sn.toString() };   //ajax这里传参时，如果是数值，请转换为字符串传
    var sJson = JSON.stringify(oJson);
    return new Promise((resolve, reject) => {
    $.ajax({
        url: 'http://127.0.0.1:17681',
        data: 'json=' + sJson,
        dataType: "jsonp",
        jsonp: "callback",
        jsonpCallback: "jsonpcallback",
		timeout: 1000,
        success: function(ojson) {
            if (ojson[0].ret) {
                resolve(0);
            } else {
                reject(new Error("Initialization failed"));
            }
        },
        error: function (xhr, textStatus, errorThrown) {
            reject(new Error(`Web request error in Initialize: ${textStatus} - ${errorThrown}`));
		}
    });
  });
}

async function Lock32_Function(rand){
    try {

                const sn = await getSn();  //返回查找到的第一个加密锁的SN
                if (!sn) {
                    throw new Error("SN retrieval failed or is invalid");
                }

                const initdog = await Initialize(sn);  //初始化指定SN的加密锁
                if(initdog != 0){
                    throw new Error("Initialize Lock Err!");
                }

    			var oJsonLock = { "function": "Lock32_Function", "sn": sn.toString(), "rand": rand.toString()};   //调用校验算法返回加密锁校验值
				var sJsonLock = JSON.stringify(oJsonLock);
                return new Promise((resolve,reject) => {
                $.ajax({
                    url: 'http://127.0.0.1:17681',
                    data: 'json=' + sJsonLock,
                    dataType: "jsonp",
                    jsonp: "callback",
                    jsonpCallback: "jsonpcallback",
                    success: function(ojson) {
//                      var sjson = JSON.stringify(ojson[0]);
                        if (ojson[0].ret) {
                          resolve(ojson[0].lock);
                        } else {
                            reject(new Error("Get Lock32Value Err or invalid response format"));
                        }
                    },
                    error: function (xhr, textStatus, errorThrown) {
                        reject(new Error(`Web request error in Lock32_Function: ${textStatus} - ${errorThrown}`));
                    }
                });
            });
            } catch (error) {
                alert(`Error in Lock32_Function: ${error.message}`);
                throw error; // 抛出错误以便外部捕获
            }
//	var pac=0;
//	pac += 9;
}
