const char* inicio_HTML = 
    R"rawliteral(
        <!DOCTYPE html>
        <html lang="pt-BR">
        <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1.0">
            <title>Interface Básica</title>
            <style>
                /* Reset básico e estilo minimalista */
                * {
                    margin: 0;
                    padding: 0;
                    box-sizing: border-box;
                }

                body {
                    background: #f5f7fa;
                    font-family: 'Segoe UI', Roboto, system-ui, -apple-system, sans-serif;
                    min-height: 100vh;
                    display: flex;
                    align-items: center;
                    justify-content: center;
                    padding: 1rem;
                }

                .card {
                    background: #ffffff;
                    max-width: 700px;
                    width: 100%;
                    padding: 3rem 2rem;
                    border-radius: 2rem;
                    box-shadow: 0 20px 40px -12px rgba(0, 0, 0, 0.15);
                    text-align: center;
                    transition: transform 0.2s ease;
                    border: 1px solid rgba(0, 0, 0, 0.02);
                }

                .card:hover {
                    transform: scale(1.01);
                }

                .titulo {
                    font-size: clamp(2.2rem, 10vw, 4rem);
                    font-weight: 700;
                    letter-spacing: 0.02em;
                    color: #0b2b40;
                    word-break: break-word;
                    line-height: 1.2;
                }

                /* Destaque sutil para a palavra "TESTE" */
                .titulo span {
                    display: inline-block;
                    background: linear-gradient(145deg, #0e3b4f, #1b5a77);
                    color: white;
                    padding: 0.1rem 0.6rem;
                    border-radius: 1.5rem;
                    font-weight: 700;
                    box-shadow: 0 4px 8px rgba(0, 40, 60, 0.2);
                    margin: 0 0.05rem;
                }

                /* Efeito decorativo discreto */
                .subtexto {
                    margin-top: 1.8rem;
                    font-size: 0.9rem;
                    color: #6b7a8a;
                    border-top: 1px solid #e9edf2;
                    padding-top: 1.8rem;
                    letter-spacing: 0.3px;
                    font-weight: 400;
                    opacity: 0.7;
                }

                /* Ajuste para telas muito pequenas */
                @media (max-width: 400px) {
                    .card {
                        padding: 2rem 1rem;
                        border-radius: 1.5rem;
                    }
                    .titulo span {
                        padding: 0.1rem 0.4rem;
                    }
                }
            </style>
        </head>
        <body>
            <div class="card">
                <h1 class="titulo">
                    <span>TESTE</span> BEM SUCEDIDO
                </h1>
                <!-- Pequeno detalhe extra, mantendo o foco no texto principal -->
                <div class="subtexto">✔ interface básica • pronto para uso</div>
            </div>
        </body>
        </html>
    )rawliteral";