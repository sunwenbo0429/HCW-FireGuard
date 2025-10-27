/**
 * 控制台验证脚本 - tem 格式支持检查
 * 
 * 使用方法:
 * 1. 打开小程序开发者工具
 * 2. 切换到"实时监控"页面
 * 3. 在控制台中复制粘贴此脚本
 * 4. 按回车执行
 * 
 * 脚本会模拟接收不同格式的数据，验证是否都能正确处理
 */

console.log('🔍 开始验证 tem 格式支持...\n');

// 获取当前页面实例
const pages = getCurrentPages();
const currentPage = pages[pages.length - 1];

if (!currentPage) {
  console.error('❌ 无法获取当前页面');
} else {
  console.log('✅ 当前页面:', currentPage.route);
  console.log('');
  
  // 检查是否有 updateChartWithMqttData 方法
  if (typeof currentPage.updateChartWithMqttData === 'function') {
    console.log('✅ 找到 updateChartWithMqttData 方法\n');
    
    // 测试数据集
    const testCases = [
      {
        name: 'STM32格式 (tem/hum)',
        data: { tem: 28.5, hum: 65.3 },
        expected: { temperature: 28.5, humidity: 65.3 }
      },
      {
        name: 'Web格式 (temp/hum)',
        data: { temp: 30.2, hum: 68.0 },
        expected: { temperature: 30.2, humidity: 68.0 }
      },
      {
        name: '标准格式 (temperature/humidity)',
        data: { temperature: 32.0, humidity: 70.5 },
        expected: { temperature: 32.0, humidity: 70.5 }
      },
      {
        name: '混合格式 (temperature 优先)',
        data: { temperature: 25.0, temp: 26.0, tem: 27.0, hum: 60.0 },
        expected: { temperature: 25.0, humidity: 60.0 }
      },
      {
        name: '混合格式 (temp 优先)',
        data: { temp: 26.0, tem: 27.0, hum: 62.0 },
        expected: { temperature: 26.0, humidity: 62.0 }
      },
      {
        name: '仅 tem 格式',
        data: { tem: 27.0, hum: 64.0 },
        expected: { temperature: 27.0, humidity: 64.0 }
      }
    ];
    
    console.log('📊 开始测试各种数据格式...\n');
    console.log('━'.repeat(60));
    
    let passedCount = 0;
    let failedCount = 0;
    
    testCases.forEach((testCase, index) => {
      console.log(`\n测试 ${index + 1}: ${testCase.name}`);
      console.log('输入数据:', JSON.stringify(testCase.data));
      
      // 保存原始数据
      const originalTempData = [...currentPage.chartData.temperature];
      const originalHumData = [...currentPage.chartData.humidity];
      const originalLabels = [...currentPage.chartLabels];
      
      // 执行测试
      try {
        currentPage.updateChartWithMqttData(testCase.data);
        
        // 检查数据是否正确添加
        const newTempValue = currentPage.chartData.temperature[currentPage.chartData.temperature.length - 1];
        const newHumValue = currentPage.chartData.humidity[currentPage.chartData.humidity.length - 1];
        
        const tempMatches = Math.abs(newTempValue - testCase.expected.temperature) < 0.01;
        const humMatches = Math.abs(newHumValue - testCase.expected.humidity) < 0.01;
        
        if (tempMatches && humMatches) {
          console.log('✅ 测试通过');
          console.log(`   温度: ${newTempValue}°C (预期: ${testCase.expected.temperature}°C)`);
          console.log(`   湿度: ${newHumValue}% (预期: ${testCase.expected.humidity}%)`);
          passedCount++;
        } else {
          console.error('❌ 测试失败');
          console.error(`   温度: ${newTempValue}°C (预期: ${testCase.expected.temperature}°C) ${tempMatches ? '✅' : '❌'}`);
          console.error(`   湿度: ${newHumValue}% (预期: ${testCase.expected.humidity}%) ${humMatches ? '✅' : '❌'}`);
          failedCount++;
        }
        
        // 恢复原始数据
        currentPage.chartData.temperature = originalTempData;
        currentPage.chartData.humidity = originalHumData;
        currentPage.chartLabels = originalLabels;
        
      } catch (error) {
        console.error('❌ 测试异常:', error.message);
        failedCount++;
      }
    });
    
    console.log('\n' + '━'.repeat(60));
    console.log('\n📈 测试结果汇总:');
    console.log(`   总测试数: ${testCases.length}`);
    console.log(`   ✅ 通过: ${passedCount}`);
    console.log(`   ❌ 失败: ${failedCount}`);
    console.log(`   成功率: ${((passedCount / testCases.length) * 100).toFixed(1)}%`);
    
    if (failedCount === 0) {
      console.log('\n🎉 恭喜！所有测试都通过了！');
      console.log('✅ 小程序已正确支持 tem、temp、temperature 三种格式');
    } else {
      console.warn('\n⚠️ 有些测试失败了，请检查代码修复');
    }
    
  } else {
    console.error('❌ 当前页面不是监控页面或方法不存在');
    console.log('💡 请切换到"实时监控"页面后重试');
  }
}

console.log('\n' + '='.repeat(60));
console.log('');

// 额外信息
console.log('💡 提示:');
console.log('   1. 如果测试失败，请确保代码已正确修改');
console.log('   2. 检查 pages/monitor/monitor.js 第 117-119 行');
console.log('   3. 检查 app.js 第 546-552 行');
console.log('   4. 确保支持 tem/temp/temperature 三种键名');
console.log('');
console.log('📚 相关文档:');
console.log('   - ✅已修复-tem键名支持.md');
console.log('   - ⚡tem格式修复-快速指南.md');
console.log('');

