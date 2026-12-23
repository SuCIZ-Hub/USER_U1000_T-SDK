// 通用 JSONP 调用封装
function SendAjax(sJson, onSuccess, onError, retryCount) {
    retryCount = retryCount || 0; // 默认赋0

    try {
        $.ajax({
            url: 'http://127.0.0.20:17681',  
            data: { json: sJson,
                    charset: document.charset || document.characterSet },//使用对象传参，自动告诉后端页面编码              
            dataType: "jsonp",                  // 指定 JSONP
            jsonp: "callback",                  // 后端通过 callback=xxx 获取
            jsonpCallback: "jsonpcallback_" + Math.random().toString(36).slice(2),  // 随机回调名，避免冲突
//          jsonpCallback: "jsonpcallback",  // 固定回调名
            timeout: 3000,
            success: function (resp) {
                if (typeof onSuccess === 'function') {
                    onSuccess(resp);
                }
            },
            error: function (xhr, textStatus, errorThrown) {
                if (retryCount < 1) { // 冗余设计：错误后重试一次
                    console.warn("AJAX error, retrying once...:", textStatus, errorThrown);
                    SendAjax(sJson, onSuccess, onError, retryCount + 1);// 再次做同样调用，重试一次
                    return;
                }
                ////错误处理，先内部处理（ 标红状态提示）
                const div = document.getElementById("div_Status");
                const status = document.getElementById("status");
                if (div && status) {
                    div.style.backgroundColor = "#ff4040";
                    status.textContent = "本地服务连接失败，请检查插件是否启动、端口是否被占用或被防火墙拦截。(" + textStatus + ")";
                }
                console.error("AJAX error:", textStatus, errorThrown);
                if (typeof onError === 'function') {// 如果外部有传 onError 回调，就调用它
                    onError(xhr, textStatus, errorThrown);
                }
            }
        });
    } catch (error) {
        alert(`Web request error in SendAjax: ${error.message}`);
        throw error;// 抛出错误以便外部捕获
    }
}

// ------------------------------------------------------------
// 获取加密锁 SN
// ------------------------------------------------------------
function getSn() {
    return new Promise((resolve, reject) => {
        const oJson = { "function": "GetSn" };
        const sJson = JSON.stringify(oJson);

        SendAjax(sJson, function (resp) {
            const data = Array.isArray(resp) ? resp[0] : resp;
            if (data && data.ret && data.sn && data.sn.length > 0) {
                resolve(data.sn[0]); // 成功时返回获得的第一个sn
            } else {
                reject(new Error("SN retrieval failed"));
            }
        }, reject);
    });
}

// ------------------------------------------------------------
// 初始化加密锁
// ------------------------------------------------------------
async function Initialize(sn) {
    const oJson = { "function": "InitiateLock", "sn": sn.toString() };//ajax这里传参时，如果是数值，请转换为字符串传
    const sJson = JSON.stringify(oJson);

    return new Promise((resolve, reject) => {
        SendAjax(sJson, function (resp) {
            const data = Array.isArray(resp) ? resp[0] : resp;
            if (data && data.ret) {
                resolve(0);
            } else {
                reject(new Error("Initialization failed"));
            }
        }, reject);
    });
}

// ------------------------------------------------------------
// 执行 Lock32_Function 校验算法
// ------------------------------------------------------------
async function Lock32_Function(rand) {
    const sn = await getSn(); // //返回查找到的第一个加密锁的SN
    if (!sn) throw new Error("SN retrieval failed or invalid");

    const initDog = await Initialize(sn);//初始化指定SN的加密锁
    if (initDog !== 0) throw new Error("Initialize Lock Err!");

    const oJsonLock = { "function": "Lock32_Function", "sn": sn.toString(), "rand": rand.toString() };//调用校验算法返回加密锁校验值
    const sJsonLock = JSON.stringify(oJsonLock);

    return new Promise((resolve, reject) => {
        SendAjax(sJsonLock, function (resp) {
            const data = Array.isArray(resp) ? resp[0] : resp;
            if (data && data.ret && data.lock) {
                resolve(data.lock);
            } else {
                reject(new Error("Get Lock32Value Err or invalid response format"));
            }
        }, reject);
    });
}
