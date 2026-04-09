FROM ubuntu:22.04

# Установка зависимостей
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libpq-dev \
    libpoco-dev \
    && rm -rf /var/lib/apt/lists/*

# Рабочая директория
WORKDIR /app

# Копирование файлов проекта
COPY CMakeLists.txt .
COPY src ./src
COPY include ./include

# Создание директории сборки и компиляция
RUN mkdir -p build && \
    cd build && \
    cmake .. && \
    make -j4

# Так как WORKDIR был /app, а мы делали cd build, 
# исполняемый файл находится в /app/build/api.
# Но для удобства изменим WORKDIR на build, чтобы запускать ./api
WORKDIR /app/build

EXPOSE 8080

# Запуск исполняемого файла из текущей директории (build)
CMD ["./api"]