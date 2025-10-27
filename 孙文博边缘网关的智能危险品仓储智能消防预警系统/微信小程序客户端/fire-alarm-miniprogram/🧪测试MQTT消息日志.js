/**
 * 🧪 测试MQTT消息日志功能
 * 
 * 这个脚本用于测试首页的MQTT消息日志功能
 * 可以在微信开发者工具的控制台中运行
 */

// ==================== 测试配置 ====================

const TEST_CONFIG = {
  // 测试间隔（毫秒）
  interval: 2000,
  
  // 测试消息数量
  messageCount: 10,
  
  // MQTT主题前缀
  topicPrefix: 'fire-alarm'
};

// ==================== 测试数据 ====================

// 传感器数据测试消息
const sensorMessages = [
  {
    topic: 'fire-alarm/sensor/data',
    payload: {
      temp: 25.5,
      hum: 45,
      press: 101.3,
      timestamp: Date.now()
    }
  },
  {
    topic: 'fire-alarm/sensor/temperature',
    payload: {
      temperature: 26.8,
      unit: '°C',
      sensor_id: 'TEMP_001'
    }
  },
  {
    topic: 'fire-alarm/sensor/humidity',
    payload: {
      humidity: 52.3,
      unit: '%',
      sensor_id: 'HUM_001'
    }
  }
];

// 控制消息
const controlMessages = [
  {
    topic: 'fire-alarm/control/led',
    payload: {
      led: 1,
      state: 'on',
      brightness: 100
    }
  },
  {
    topic: 'fire-alarm/control/buzzer',
    payload: {
      buzzer: 1,
      state: 'on',
      frequency: 2000
    }
  },
  {
    topic: 'fire-alarm/control/relay',
    payload: {
      relay: 1,
      state: 'off'
    }
  }
];

// 警报消息
const alarmMessages = [
  {
    topic: 'fire-alarm/alarm/fire',
    payload: {
      type: 'fire',
      level: 3,
      message: '检测到火灾！',
      location: 'A区1层'
    }
  },
  {
    topic: 'fire-alarm/alarm/smoke',
    payload: {
      type: 'smoke',
      level: 2,
      message: '烟雾浓度异常',
      value: 75
    }
  },
  {
    topic: 'fire-alarm/alert/temperature',
    payload: {
      type: 'temperature',
      level: 1,
      message: '温度过高',
      value: 45.5
    }
  }
];

// 系统消息
const systemMessages = [
  {
    topic: 'fire-alarm/system/status',
    payload: {
      status: 'online',
      uptime: 3600,
      memory: '512KB'
    }
  },
  {
    topic: 'fire-alarm/system/heartbeat',
    payload: {
      timestamp: Date.now(),
      status: 'ok'
    }
  },
  {
    topic: 'fire-alarm/info',
    payload: 'System initialized successfully'
  }
];

// ==================== 测试函数 ====================

/**
 * 获取随机消息
 */
function getRandomMessage() {
  const allMessages = [
    ...sensorMessages,
    ...controlMessages,
    ...alarmMessages,
    ...systemMessages
  ];
  
  const index = Math.floor(Math.random() * allMessages.length);
  return allMessages[index];
}

/**
 * 发送测试消息
 */
function sendTestMessage(message) {
  const app = getApp();
  
  if (!app.mqttClient || !app.mqttClient.connected) {
    console.error('[测试] MQTT客户端未连接');
    return false;
  }
  
  try {
    const payload = typeof message.payload === 'string' 
      ? message.payload 
      : JSON.stringify(message.payload);
    
    app.mqttClient.publish(message.topic, payload);
    
    console.log('[测试] 已发送消息:', {
      topic: message.topic,
      payload: payload
    });
    
    return true;
  } catch (error) {
    console.error('[测试] 发送消息失败:', error);
    return false;
  }
}

/**
 * 运行单次测试
 */
function runSingleTest() {
  console.log('\n========== 单次测试 ==========');
  const message = getRandomMessage();
  const success = sendTestMessage(message);
  
  if (success) {
    console.log('✅ 测试成功！请查看首页的MQTT消息日志');
  } else {
    console.log('❌ 测试失败！请检查MQTT连接状态');
  }
}

/**
 * 运行批量测试
 */
function runBatchTest(count = TEST_CONFIG.messageCount, interval = TEST_CONFIG.interval) {
  console.log('\n========== 批量测试 ==========');
  console.log(`将发送 ${count} 条消息，间隔 ${interval}ms`);
  
  let sentCount = 0;
  let failCount = 0;
  
  const timer = setInterval(() => {
    const message = getRandomMessage();
    const success = sendTestMessage(message);
    
    if (success) {
      sentCount++;
      console.log(`✅ [${sentCount}/${count}] 消息已发送`);
    } else {
      failCount++;
      console.log(`❌ [${sentCount}/${count}] 消息发送失败`);
    }
    
    if (sentCount + failCount >= count) {
      clearInterval(timer);
      console.log('\n========== 测试完成 ==========');
      console.log(`成功: ${sentCount}条`);
      console.log(`失败: ${failCount}条`);
      console.log('请查看首页的MQTT消息日志查看结果');
    }
  }, interval);
  
  return timer;
}

/**
 * 测试所有类型的消息
 */
function testAllTypes() {
  console.log('\n========== 测试所有类型 ==========');
  
  const testSequence = [
    { name: '传感器消息', messages: sensorMessages },
    { name: '控制消息', messages: controlMessages },
    { name: '警报消息', messages: alarmMessages },
    { name: '系统消息', messages: systemMessages }
  ];
  
  let index = 0;
  let msgIndex = 0;
  
  const timer = setInterval(() => {
    if (index >= testSequence.length) {
      clearInterval(timer);
      console.log('\n✅ 所有类型测试完成！');
      return;
    }
    
    const current = testSequence[index];
    
    if (msgIndex >= current.messages.length) {
      index++;
      msgIndex = 0;
      return;
    }
    
    console.log(`\n[${current.name}] 第 ${msgIndex + 1}/${current.messages.length} 条`);
    sendTestMessage(current.messages[msgIndex]);
    msgIndex++;
    
  }, TEST_CONFIG.interval);
  
  return timer;
}

/**
 * 模拟真实数据流
 */
function simulateRealData(duration = 30000) {
  console.log('\n========== 模拟真实数据流 ==========');
  console.log(`将运行 ${duration / 1000} 秒`);
  
  let count = 0;
  const startTime = Date.now();
  
  // 传感器数据 - 每2秒
  const sensorTimer = setInterval(() => {
    const message = {
      topic: 'fire-alarm/sensor/data',
      payload: {
        temp: (20 + Math.random() * 10).toFixed(1),
        tem: (20 + Math.random() * 10).toFixed(1),
        hum: (40 + Math.random() * 20).toFixed(1),
        press: (100 + Math.random() * 2).toFixed(1),
        timestamp: Date.now()
      }
    };
    sendTestMessage(message);
    count++;
  }, 2000);
  
  // 心跳 - 每5秒
  const heartbeatTimer = setInterval(() => {
    const message = {
      topic: 'fire-alarm/system/heartbeat',
      payload: {
        timestamp: Date.now(),
        status: 'ok',
        uptime: Date.now() - startTime
      }
    };
    sendTestMessage(message);
    count++;
  }, 5000);
  
  // 随机控制 - 每8秒
  const controlTimer = setInterval(() => {
    const message = controlMessages[Math.floor(Math.random() * controlMessages.length)];
    sendTestMessage(message);
    count++;
  }, 8000);
  
  // 定时停止
  setTimeout(() => {
    clearInterval(sensorTimer);
    clearInterval(heartbeatTimer);
    clearInterval(controlTimer);
    console.log(`\n✅ 模拟完成！共发送 ${count} 条消息`);
  }, duration);
  
  return { sensorTimer, heartbeatTimer, controlTimer };
}

/**
 * 测试消息格式化
 */
function testMessageFormatting() {
  console.log('\n========== 测试消息格式化 ==========');
  
  const messages = [
    {
      name: '简单JSON',
      topic: 'test/json',
      payload: { test: 'simple' }
    },
    {
      name: '嵌套JSON',
      topic: 'test/nested',
      payload: {
        data: {
          sensor: {
            temp: 25,
            hum: 45
          }
        }
      }
    },
    {
      name: '纯文本',
      topic: 'test/text',
      payload: 'This is a plain text message'
    },
    {
      name: '长消息',
      topic: 'test/long',
      payload: {
        message: 'A'.repeat(100),
        array: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
      }
    }
  ];
  
  messages.forEach((msg, index) => {
    setTimeout(() => {
      console.log(`\n[${msg.name}]`);
      sendTestMessage(msg);
    }, index * 1000);
  });
}

// ==================== 导出测试函数 ====================

console.log(`
╔══════════════════════════════════════════════╗
║      🧪 MQTT消息日志测试工具               ║
╚══════════════════════════════════════════════╝

可用的测试命令：

1. runSingleTest()
   - 发送一条随机测试消息

2. runBatchTest(count, interval)
   - 批量发送测试消息
   - count: 消息数量（默认10）
   - interval: 间隔毫秒（默认2000）
   
3. testAllTypes()
   - 测试所有消息类型（传感器/控制/警报/系统）

4. simulateRealData(duration)
   - 模拟真实数据流
   - duration: 持续时间毫秒（默认30000）

5. testMessageFormatting()
   - 测试各种消息格式

使用示例：
  runSingleTest()              // 发送单条消息
  runBatchTest(5, 1000)        // 发送5条，间隔1秒
  testAllTypes()               // 测试所有类型
  simulateRealData(60000)      // 模拟60秒
  testMessageFormatting()      // 测试格式化

注意：
- 确保MQTT已连接
- 打开首页查看消息日志
- 可在控制台查看日志输出
`);

// 导出到全局
if (typeof module !== 'undefined' && module.exports) {
  module.exports = {
    runSingleTest,
    runBatchTest,
    testAllTypes,
    simulateRealData,
    testMessageFormatting
  };
} else {
  // 在浏览器环境中导出到window
  window.MqttLogTest = {
    runSingleTest,
    runBatchTest,
    testAllTypes,
    simulateRealData,
    testMessageFormatting
  };
}

