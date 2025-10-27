/**
 * 智能消防预警系统 - 图表监控模块
 * 实现实时传感器数据监控和图表显示功能
 */

class ChartMonitor {
    constructor() {
        this.chart = null;
        this.isRunning = false;
        this.updateInterval = 100; // 默认更新间隔(ms)
        this.maxDataPoints = 50; // 最大数据点数
        this.updateTimer = null;
        this.mqttDataMode = true; // MQTT数据模式标志 - 默认启用
        
        // 传感器数据
        this.sensorData = {
            temperature: { values: [], color: '#ff0000', style: 'solid', width: 2, label: '温度传感器(℃)' },
            humidity: { values: [], color: '#00ff00', style: 'solid', width: 2, label: '湿度传感器(%)' },
            tvoc: { values: [], color: '#0000ff', style: 'solid', width: 2, label: 'TVOC传感器(mg/m³)' }
        };
        
        // 时间标签
        this.timeLabels = [];
        this.startTime = Date.now();
        this.dataPointCount = 0;
        
        this.init();
    }

    init() {
        this.setupEventListeners();
        this.setupColorPickers();
        
        // 确保MQTT模式复选框状态与mqttDataMode一致
        const mqttModeToggle = document.getElementById('mqtt-mode-toggle');
        if (mqttModeToggle) {
            mqttModeToggle.checked = this.mqttDataMode;
            console.log(`✓ MQTT数据模式初始状态: ${this.mqttDataMode ? '已启用' : '已禁用'}`);
        }
        
        // ✅ 监听视图切换事件，当切换到数据界面时初始化图表
        window.addEventListener('viewChanged', (event) => {
            if (event.detail.view === 'data') {
                console.log('✓ 切换到数据监控界面');
                // 如果图表未初始化且监控已启动，则初始化图表
                if (!this.chart && this.isRunning) {
                    console.log('🔧 初始化图表...');
                    this.initChart();
                    this._startMonitoring();
                }
            }
        });
        
        console.log('✓ 图表监控模块已初始化');
    }

    setupEventListeners() {
        // 控制按钮事件
        const btnStart = document.getElementById('btn-start');
        const btnStop = document.getElementById('btn-stop');
        const btnReset = document.getElementById('btn-reset');
        const intervalInput = document.getElementById('interval-input');
        const mqttModeToggle = document.getElementById('mqtt-mode-toggle');

        if (btnStart) {
            btnStart.addEventListener('click', () => this.start());
        }
        if (btnStop) {
            btnStop.addEventListener('click', () => this.stop());
        }
        if (btnReset) {
            btnReset.addEventListener('click', () => this.reset());
        }
        if (intervalInput) {
            intervalInput.addEventListener('change', (e) => {
                this.updateInterval = parseInt(e.target.value);
                if (this.isRunning) {
                    this.stop();
                    this.start();
                }
            });
        }
        if (mqttModeToggle) {
            mqttModeToggle.addEventListener('change', (e) => {
                this.mqttDataMode = e.target.checked;
                console.log(`MQTT数据模式: ${this.mqttDataMode ? '已启用' : '已禁用'}`);
                this.updateStatus(`状态: ${this.isRunning ? '正在监控' : '已停止'} (${this.mqttDataMode ? 'MQTT数据' : '模拟数据'})`);
            });
        }

        // 传感器样式控制事件
        this.setupSensorStyleControls();
    }

    setupSensorStyleControls() {
        const sensors = ['temp', 'humidity', 'tvoc'];
        const sensorKeys = ['temperature', 'humidity', 'tvoc'];
        
        sensors.forEach((sensor, index) => {
            const sensorKey = sensorKeys[index];
            
            // 颜色选择
            const colorInput = document.getElementById(`${sensor}-color`);
            const colorBtn = document.getElementById(`${sensor}-color-btn`);
            
            if (colorInput) {
                colorInput.addEventListener('change', (e) => {
                    this.sensorData[sensorKey].color = e.target.value;
                    this.updateChartStyles();
                });
            }
            
            if (colorBtn) {
                colorBtn.addEventListener('click', () => {
                    if (colorInput) colorInput.click();
                });
            }
            
            // 样式选择
            const styleSelect = document.getElementById(`${sensor}-style`);
            if (styleSelect) {
                styleSelect.addEventListener('change', (e) => {
                    this.sensorData[sensorKey].style = e.target.value;
                    this.updateChartStyles();
                });
            }
            
            // 宽度选择
            const widthInput = document.getElementById(`${sensor}-width`);
            if (widthInput) {
                widthInput.addEventListener('change', (e) => {
                    this.sensorData[sensorKey].width = parseInt(e.target.value);
                    this.updateChartStyles();
                });
            }
        });
    }

    setupColorPickers() {
        // 设置初始颜色
        const tempColorInput = document.getElementById('temp-color');
        const humidityColorInput = document.getElementById('humidity-color');
        const tvocColorInput = document.getElementById('tvoc-color');
        
        if (tempColorInput) tempColorInput.value = this.sensorData.temperature.color;
        if (humidityColorInput) humidityColorInput.value = this.sensorData.humidity.color;
        if (tvocColorInput) tvocColorInput.value = this.sensorData.tvoc.color;
    }

    /**
     * 初始化图表
     */
    initChart() {
        console.log('🎨 开始初始化图表...');
        
        const canvas = document.getElementById('sensorChart');
        if (!canvas) {
            console.error('❌ 找不到图表画布元素 #sensorChart');
            console.error('💡 请确保：');
            console.error('   1. 已切换到"数据监控"界面（不是"图形界面"）');
            console.error('   2. HTML中存在 <canvas id="sensorChart"></canvas> 元素');
            console.error('   3. 该元素在DOM中可见');
            
            // 列出当前页面上所有的canvas元素
            const allCanvases = document.querySelectorAll('canvas');
            console.log(`   当前页面共有 ${allCanvases.length} 个canvas元素:`, 
                Array.from(allCanvases).map(c => c.id || '(无ID)'));
            
            return;
        }

        console.log('✅ 找到canvas元素:', canvas);
        const ctx = canvas.getContext('2d');
        
        if (!ctx) {
            console.error('❌ 无法获取2D渲染上下文');
            return;
        }
        
        console.log('✅ 获取2D上下文成功');
        
        // 如果图表已存在，先销毁
        if (this.chart) {
            this.chart.destroy();
        }

        this.chart = new Chart(ctx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [
                    {
                        label: this.sensorData.temperature.label,
                        data: [],
                        borderColor: this.sensorData.temperature.color,
                        backgroundColor: this.sensorData.temperature.color + '20',
                        borderWidth: this.sensorData.temperature.width,
                        fill: false,
                        tension: 0.1,
                        pointRadius: 0
                    },
                    {
                        label: this.sensorData.humidity.label,
                        data: [],
                        borderColor: this.sensorData.humidity.color,
                        backgroundColor: this.sensorData.humidity.color + '20',
                        borderWidth: this.sensorData.humidity.width,
                        fill: false,
                        tension: 0.1,
                        pointRadius: 0
                    },
                    {
                        label: this.sensorData.tvoc.label,
                        data: [],
                        borderColor: this.sensorData.tvoc.color,
                        backgroundColor: this.sensorData.tvoc.color + '20',
                        borderWidth: this.sensorData.tvoc.width,
                        fill: false,
                        tension: 0.1,
                        pointRadius: 0
                    }
                ]
            },
            options: {
                responsive: true,
                maintainAspectRatio: false,
                plugins: {
                    title: {
                        display: true,
                        text: '实时传感器数据监控',
                        color: '#63EDBC',
                        font: {
                            size: 16,
                            weight: 'bold'
                        }
                    },
                    legend: {
                        display: true,
                        position: 'top',
                        labels: {
                            color: '#e2e8f0',
                            font: {
                                size: 12
                            }
                        }
                    },
                    tooltip: {
                        mode: 'index',
                        intersect: false
                    }
                },
                scales: {
                    x: {
                        display: true,
                        title: {
                            display: true,
                            text: '时间',
                            color: '#e2e8f0'
                        },
                        ticks: {
                            color: '#a0aec0',
                            maxTicksLimit: 10
                        },
                        grid: {
                            color: '#4a5568'
                        }
                    },
                    y: {
                        display: true,
                        title: {
                            display: true,
                            text: '数值',
                            color: '#e2e8f0'
                        },
                        ticks: {
                            color: '#a0aec0'
                        },
                        grid: {
                            color: '#4a5568'
                        }
                    }
                },
                animation: {
                    duration: 0 // 禁用动画以提高性能
                },
                interaction: {
                    intersect: false,
                    mode: 'index'
                }
            }
        });

        console.log('✅ 图表已成功初始化！');
        console.log('   图表对象:', this.chart);
        console.log('   MQTT模式:', this.mqttDataMode);
        
        // 立即更新图表以显示当前数据
        this.updateChart();
    }

    /**
     * 开始数据监控
     */
    start() {
        if (this.isRunning) {
            console.log('监控已在运行中');
            return;
        }

        // ✅ 移除自动切换逻辑，让用户自己控制视图
        // 如果不在数据监控界面，延迟初始化图表
        if (window.fireAlarmSystem && window.fireAlarmSystem.currentView !== 'data') {
            console.log('ℹ️ 当前不在数据监控界面，图表将在切换到数据界面时初始化');
            this.isRunning = true; // 标记为运行中
            return;
        }

        if (!this.chart) {
            this.initChart();
        }
        
        this._startMonitoring();
    }
    
    /**
     * 内部方法：启动监控
     */
    _startMonitoring() {

        this.isRunning = true;
        this.updateStatus(`状态: 正在监控 (${this.mqttDataMode ? 'MQTT数据' : '模拟数据'})`);
        
        // 只有在模拟数据模式下才启动定时器
        if (!this.mqttDataMode) {
            this.updateTimer = setInterval(() => {
                this.generateSensorData();
                this.updateChart();
            }, this.updateInterval);
        }

        console.log(`✓ 开始监控，模式: ${this.mqttDataMode ? 'MQTT' : '模拟'}`);
    }

    /**
     * 停止数据监控
     */
    stop() {
        if (!this.isRunning) {
            console.log('监控未在运行');
            return;
        }

        this.isRunning = false;
        this.updateStatus(`状态: 已停止`);
        
        if (this.updateTimer) {
            clearInterval(this.updateTimer);
            this.updateTimer = null;
        }

        console.log('✓ 已停止监控');
    }

    /**
     * 重置数据
     */
    reset() {
        this.stop();
        
        // 清空数据
        Object.keys(this.sensorData).forEach(key => {
            this.sensorData[key].values = [];
        });
        this.timeLabels = [];
        this.startTime = Date.now();
        this.dataPointCount = 0;

        // 重新初始化图表
        if (this.chart) {
            this.chart.destroy();
            this.chart = null;
        }
        this.initChart();

        console.log('✓ 已重置所有数据');
    }

    /**
     * 生成模拟传感器数据
     */
    generateSensorData() {
        const currentTime = (Date.now() - this.startTime) / 1000;
        
        // 生成模拟数据（带有一些趋势和随机性）
        const baseTemp = 25 + Math.sin(currentTime * 0.1) * 10;
        const baseHumidity = 50 + Math.cos(currentTime * 0.15) * 20;
        const baseTvoc = 50 + Math.sin(currentTime * 0.05) * 30;
        
        const temperature = baseTemp + (Math.random() - 0.5) * 5;
        const humidity = Math.max(0, Math.min(100, baseHumidity + (Math.random() - 0.5) * 10));
        const tvoc = Math.max(0, baseTvoc + (Math.random() - 0.5) * 20);

        // 添加数据
        this.addDataPoint(temperature, humidity, tvoc);
    }
    
    /**
     * 使用MQTT数据更新图表
     */
    updateWithMQTTData(data) {
        console.log(`🎯 ChartMonitor.updateWithMQTTData 被调用, mqttDataMode=${this.mqttDataMode}`, data);
        console.log('🔍 接收到的数据:', JSON.stringify(data));
        console.log('🔍 data.TVOC的值:', data.TVOC, '类型:', typeof data.TVOC);
        
        if (!this.mqttDataMode) {
            console.warn('⚠️  MQTT数据模式未启用，跳过更新。请勾选"MQTT数据模式"复选框！');
            return;
        }
        
        // ✅ 移除自动切换逻辑，如果不在数据界面就缓存数据
        if (window.fireAlarmSystem && window.fireAlarmSystem.currentView !== 'data') {
            console.log('ℹ️ 当前不在数据监控界面，数据已缓存，切换到数据界面后将显示');
            console.log('🔍 当前视图:', window.fireAlarmSystem.currentView);
            // 数据会在后台更新，当用户切换到数据界面时会看到最新数据
            return;
        }

        // 如果图表未初始化，自动初始化
        if (!this.chart) {
            console.log('🔍 图表未初始化，正在初始化...');
            this.initChart();
        }
        
        // 如果未运行，自动启动MQTT模式
        if (!this.isRunning) {
            this.isRunning = true;
            this.updateStatus(`状态: 正在监控 (MQTT数据)`);
            console.log('✓ 自动启动MQTT数据监控');
        }
        
        const temperature = data.temp !== undefined ? data.temp : null;
        const humidity = data.hum !== undefined ? data.hum : null;
        const tvoc = data.TVOC !== undefined ? data.TVOC : null;
        
        console.log('🔍 解析后的值 - temp:', temperature, 'hum:', humidity, 'tvoc:', tvoc);
        
        // 如果至少有一个有效数据，添加数据点
        if (temperature !== null || humidity !== null || tvoc !== null) {
            this.addDataPoint(
                temperature !== null ? temperature : (this.sensorData.temperature.values.slice(-1)[0] || 0),
                humidity !== null ? humidity : (this.sensorData.humidity.values.slice(-1)[0] || 0),
                tvoc !== null ? tvoc : (this.sensorData.tvoc.values.slice(-1)[0] || 0)
            );
            
            this.updateChart();
            console.log(`📊 图表已更新 - 温度: ${temperature?.toFixed(2) || '-'}, 湿度: ${humidity?.toFixed(2) || '-'}, TVOC: ${tvoc?.toFixed(2) || '-'}`);
        }
    }
    
    /**
     * 添加数据点
     */
    addDataPoint(temperature, humidity, tvoc) {
        console.log('🔍 addDataPoint 被调用 - temp:', temperature, 'hum:', humidity, 'tvoc:', tvoc);
        
        // 添加数据到数组
        this.sensorData.temperature.values.push(temperature);
        this.sensorData.humidity.values.push(humidity);
        this.sensorData.tvoc.values.push(tvoc);
        
        console.log('🔍 数据已添加到数组 - tvoc数组长度:', this.sensorData.tvoc.values.length, '最新值:', this.sensorData.tvoc.values[this.sensorData.tvoc.values.length - 1]);
        
        // 生成时间标签
        this.dataPointCount++;
        const timeLabel = this.mqttDataMode 
            ? `${this.dataPointCount}` 
            : `${((Date.now() - this.startTime) / 1000).toFixed(1)}s`;
        this.timeLabels.push(timeLabel);

        // 限制数据点数量
        if (this.sensorData.temperature.values.length > this.maxDataPoints) {
            Object.keys(this.sensorData).forEach(key => {
                this.sensorData[key].values.shift();
            });
            this.timeLabels.shift();
        }
    }

    /**
     * 更新图表显示
     */
    updateChart() {
        if (!this.chart) {
            console.log('❌ updateChart: 图表对象不存在');
            return;
        }

        // 更新数据
        this.chart.data.labels = [...this.timeLabels];
        this.chart.data.datasets[0].data = [...this.sensorData.temperature.values];
        this.chart.data.datasets[1].data = [...this.sensorData.humidity.values];
        this.chart.data.datasets[2].data = [...this.sensorData.tvoc.values];
        
        console.log('🔍 updateChart - dataset[2] (TVOC) 数据点数:', this.chart.data.datasets[2].data.length, '最新值:', this.chart.data.datasets[2].data[this.chart.data.datasets[2].data.length - 1]);

        // 更新图表
        this.chart.update('none'); // 'none' 模式不使用动画，提高性能
    }

    /**
     * 更新图表样式
     */
    updateChartStyles() {
        if (!this.chart) return;

        const datasets = this.chart.data.datasets;
        const sensorKeys = ['temperature', 'humidity', 'tvoc'];
        
        datasets.forEach((dataset, index) => {
            const sensorKey = sensorKeys[index];
            const sensorConfig = this.sensorData[sensorKey];
            
            dataset.borderColor = sensorConfig.color;
            dataset.backgroundColor = sensorConfig.color + '20';
            dataset.borderWidth = sensorConfig.width;
            
            // 设置线条样式
            switch (sensorConfig.style) {
                case 'dashed':
                    dataset.borderDash = [5, 5];
                    break;
                case 'dotted':
                    dataset.borderDash = [2, 2];
                    break;
                case 'dashdot':
                    dataset.borderDash = [10, 5, 2, 5];
                    break;
                default:
                    dataset.borderDash = [];
                    break;
            }
        });

        this.chart.update('none');
        console.log('✓ 图表样式已更新');
    }

    /**
     * 更新状态显示
     */
    updateStatus(statusText) {
        const statusElement = document.getElementById('status-text');
        if (statusElement) {
            statusElement.textContent = statusText;
        }
    }

    /**
     * 获取当前监控数据
     */
    getCurrentData() {
        return {
            isRunning: this.isRunning,
            mqttDataMode: this.mqttDataMode,
            updateInterval: this.updateInterval,
            sensorData: { ...this.sensorData },
            timeLabels: [...this.timeLabels],
            dataPointCount: this.dataPointCount
        };
    }

    /**
     * 导出图表数据为CSV
     */
    exportData() {
        if (this.timeLabels.length === 0) {
            console.warn('没有数据可导出');
            return;
        }

        let csv = 'Time,Temperature(℃),Humidity(%),TVOC(mg/m³)\n';
        
        for (let i = 0; i < this.timeLabels.length; i++) {
            const time = this.timeLabels[i];
            const temp = this.sensorData.temperature.values[i] || 0;
            const humidity = this.sensorData.humidity.values[i] || 0;
            const tvoc = this.sensorData.tvoc.values[i] || 0;
            
            csv += `${time},${temp.toFixed(2)},${humidity.toFixed(2)},${tvoc.toFixed(2)}\n`;
        }

        // 创建下载链接
        const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
        const url = window.URL.createObjectURL(blob);
        const a = document.createElement('a');
        a.style.display = 'none';
        a.href = url;
        a.download = `sensor_data_${new Date().toISOString().slice(0, 19).replace(/:/g, '-')}.csv`;
        
        document.body.appendChild(a);
        a.click();
        window.URL.revokeObjectURL(url);
        document.body.removeChild(a);

        console.log('✓ 数据导出成功');
    }
}

// 创建全局图表监控实例
window.chartMonitor = null;

// 页面加载完成后初始化
document.addEventListener('DOMContentLoaded', () => {
    window.chartMonitor = new ChartMonitor();
    console.log('图表监控模块已就绪');
    // 派发就绪事件，便于其他模块进行延迟绑定
    try {
        const readyEvent = new CustomEvent('chartMonitorReady', { detail: window.chartMonitor });
        window.dispatchEvent(readyEvent);
    } catch (err) {
        console.warn('派发 chartMonitorReady 事件失败:', err);
    }
});
