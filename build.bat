@echo off
echo 编译贪吃蛇游戏 (带音效)...

gcc src/main_sdl.c src/graphics.c src/game_logic.c src/audio.c ^
    -I include ^
    -I SDL2-2.28.5/x86_64-w64-mingw32/include ^
    -I SDL2_mixer-2.8.0/x86_64-w64-mingw32/include ^
    -I SDL2-2.28.5/x86_64-w64-mingw32/include/SDL2 ^
    -I SDL2_mixer-2.8.0/x86_64-w64-mingw32/include/SDL2 ^
    -L SDL2-2.28.5/x86_64-w64-mingw32/lib ^
    -L SDL2_mixer-2.8.0/x86_64-w64-mingw32/lib ^
    -lmingw32 -lSDL2main -lSDL2 -lSDL2_mixer ^
    -o snake_sdl.exe

if %errorlevel% equ 0 (
    echo 编译成功! 生成 snake_sdl.exe
    echo.
    echo 注意: 运行游戏需要以下DLL文件:
    echo   - SDL2.dll
    echo   - SDL2_mixer.dll
    echo.
    echo 音频文件请放入 assets 目录:
    echo   - background.mp3 (背景音乐)
    echo   - eat.wav (吃食物音效)
    echo   - gameover.wav (游戏结束音效)
    echo   - move.wav (移动音效，可选)
) else (
    echo 编译失败!
)

pause
