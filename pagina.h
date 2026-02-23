#ifndef PAGINA_H
#define PAGINA_H

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>Ninja_DMX</title>
    <meta charset='UTF-8'>
    <meta name='viewport' content='width=device-width, initial-scale=1'>
    <style>
        body { 
            font-family: sans-serif; 
            text-align: center; 
            background: #1a1a1a; 
            color: white; 
            margin: 0; 
            padding: 20px; 
            display: flex; 
            flex-direction: column;
            align-items: center; 
            justify-content: center; 
            height: 90vh; 
        }
        .container { 
            background: #333; 
            padding: 40px 20px; 
            border-radius: 20px; 
            width: 100%; 
            max-width: 350px; 
            box-shadow: 0 10px 30px rgba(0,0,0,0.5); 
        }
        h1 { margin-top: 0; color: #007bff; letter-spacing: 2px; }
        p { color: #aaa; margin-bottom: 30px; font-size: 14px; }
        .btn { 
            background: #f39c12; 
            color: white; 
            padding: 15px; 
            border: none; 
            border-radius: 10px; 
            width: 100%; 
            cursor: pointer; 
            font-size: 16px; 
            font-weight: bold; 
            transition: 0.3s; 
        }
        .btn:hover { background: #e67e22; }
    </style>
</head>
<body>
    <div class="container">
        <h1>NINJA_DMX</h1>
        <p>Node Art-Net > DMX Wireless</p>
        <button class="btn" onclick="if(confirm('Tem certeza que deseja apagar o Wi-Fi atual e reiniciar?')) location.href='/reset_wifi'">
            CONFIGURAR NOVO WI-FI
        </button>
    </div>
</body>
</html>
)rawliteral";

#endif