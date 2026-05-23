# 音频资源目录

请将以下音频文件放入此目录：

| 文件名 | 用途 | 建议格式 | 建议时长 |
|--------|------|----------|----------|
| background.mp3 | 背景音乐 | MP3/OGG | 1-3分钟循环 |
| eat.wav | 吃食物音效 | WAV | 0.1-0.5秒 |
| gameover.wav | 游戏结束音效 | WAV | 1-2秒 |
| move.wav | 移动音效（可选） | WAV | 0.05-0.1秒 |

## 免费音效资源网站

- [Freesound](https://freesound.org/) - 免费音效库
- [OpenGameArt](https://opengameart.org/) - 游戏素材
- [Mixkit](https://mixkit.co/free-sound-effects/) - 免费音效

## 注意事项

1. 音频文件格式支持：
   - 背景音乐：**MP3** (真正的 MP3 格式，不是 M4A 改名), **OGG**, MIDI, MOD
   - 音效：WAV, AIFF

2. **重要**: 请确保音频文件是真正的 MP3 格式！
   - M4A/AAC 文件即使改名为 .mp3 也无法播放
   - 可以用 FFmpeg 转换: `ffmpeg -i input.m4a -c:a libmp3lame output.mp3`
   - 或使用在线转换器: https://online-audio-converter.com/

3. 如果没有音频文件，游戏仍可正常运行（静音模式）

4. 快捷键：
   - `M` - 切换背景音乐开关
   - `N` - 切换音效开关
