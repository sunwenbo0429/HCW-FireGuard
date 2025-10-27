/**
 * 兼容性测试脚本
 * 测试新版本 MQTT 管理器的兼容性
 */

const MqttManager = require('./utils/mqttManager_new.js');

console.log('🧪 开始兼容性测试...');

// 创建实例
const mqttManager = new MqttManager();

// 测试基本属性
console.log('✅ 基本属性测试:');
console.log('- isConnected:', typeof mqttManager.isConnected);
console.log('- isConnecting:', typeof mqttManager.isConnecting);
console.log('- client:', typeof mqttManager.client);
console.log('- config:', typeof mqttManager.config);

// 测试方法存在性
console.log('\n✅ 方法存在性测试:');
const methods = [
  'connect',
  'disconnect', 
  'subscribe',
  'publish',
  'sendSensorData',
  'publishSensorData',
  'subscribeDefaultTopics',
  'onMessage',
  'onStatus',
  'getStatus',
  'isConnectedMethod'
];

methods.forEach(method => {
  const exists = typeof mqttManager[method] === 'function';
  console.log(`- ${method}: ${exists ? '✅' : '❌'}`);
});

// 测试连接状态方法
console.log('\n✅ 连接状态测试:');
console.log('- isConnected 属性:', mqttManager.isConnected);
console.log('- isConnectedMethod():', mqttManager.isConnectedMethod());

// 测试配置
console.log('\n✅ 配置测试:');
console.log('- 服务器配置:', mqttManager.config.server);
console.log('- 主题配置:', mqttManager.config.topics);

console.log('\n🎉 兼容性测试完成！');
