let ultimoPbmBytes = null;
let wasmPronto = false;

var Module = {
    onRuntimeInitialized() {
        wasmPronto = true;
        const st = document.getElementById("status-wasm");
        if (st) {
            st.textContent = "WebAssembly pronto!";
            st.className = "msg ok";
        }

        ["btn-gerar", "btn-dv", "file-pbm", "btn-extrair"].forEach((id) => {
            const el = document.getElementById(id);
            if (el) el.disabled = false;
        });
    },
};

function calcularDigitoVerificadorJS(seteDigitos) {
    if (!/^\d{7}$/.test(seteDigitos)) return null;
    let soma = 0;
    for (let i = 0; i < 7; i++) {
        const d = Number(seteDigitos[i]);
        soma += i % 2 === 0 ? d * 3 : d * 1;
    }
    return (10 - (soma % 10)) % 10;
}

function parsearPbmP1(texto) {
    const semComentarios = texto
        .split(/\r?\n/)
        .map((linha) => linha.replace(/#.*$/, "").trim())
        .filter(Boolean)
        .join("\n");

    const cabecalhoMatch = semComentarios.match(/^P1\s+(\d+)\s+(\d+)\s+([\s\S]*)$/);
    if (!cabecalhoMatch) {
        throw new Error("Formato inválido: esperado cabeçalho PBM P1.");
    }

    const largura = Number(cabecalhoMatch[1]);
    const altura = Number(cabecalhoMatch[2]);
    const corpoPixels = cabecalhoMatch[3];

    if (!Number.isInteger(largura) || !Number.isInteger(altura) || largura <= 0 || altura <= 0) {
        throw new Error("Dimensões inválidas no PBM.");
    }

    const totalEsperado = largura * altura;
    const pixelsEncontrados = corpoPixels.match(/[01]/g) || [];
    const incompleto = pixelsEncontrados.length < totalEsperado;

    const pixels = pixelsEncontrados.slice(0, totalEsperado);
    while (pixels.length < totalEsperado) {
        pixels.push("0");
    }

    return {
        largura,
        altura,
        pixels,
        incompleto,
        totalEncontrado: pixelsEncontrados.length,
        totalEsperado,
    };
}

function desenharPbmNoCanvas(textoPbm) {
    const { largura, altura, pixels, incompleto, totalEncontrado, totalEsperado } =
        parsearPbmP1(textoPbm);
    const canvas = document.getElementById("canvas-pbm");
    const escala = largura < 300 ? 2 : 1;
    canvas.width = largura * escala;
    canvas.height = altura * escala;

    const ctx = canvas.getContext("2d");
    ctx.fillStyle = "#ffffff";
    ctx.fillRect(0, 0, canvas.width, canvas.height);
    ctx.fillStyle = "#000000";

    for (let y = 0; y < altura; y++) {
        for (let x = 0; x < largura; x++) {
            if (pixels[y * largura + x] === "1") {
                ctx.fillRect(x * escala, y * escala, escala, escala);
            }
        }
    }

    const sufixo = incompleto
        ? ` — aviso: ${totalEncontrado}/${totalEsperado} pixels no PBM`
        : "";
    document.getElementById("info-pbm").textContent =
        `Imagem ${largura}×${altura} px (escala ${escala}x)${sufixo}`;
}

function rodarExtracaoDeBytes(bytes) {
    const msg = document.getElementById("msg-extrair");
    if (!msg) return;

    const entradaVirtual = "/entrada.pbm";
    Module.FS.writeFile(entradaVirtual, bytes);

    const res = Module.ccall("web_extrair", "string", ["string"], [entradaVirtual]);
    if (res.startsWith("ERRO:")) {
        msg.textContent = res;
        msg.className = "msg err";
    } else {
        msg.textContent = `Código extraído: ${res}`;
        msg.className = "msg ok";
    }
}

document.addEventListener("DOMContentLoaded", () => {
    const btnDv = document.getElementById("btn-dv");
    if (btnDv) {
        btnDv.addEventListener("click", () => {
            const input = document.getElementById("ean-input");
            const base7 = input.value.trim().slice(0, 7);
            const dv = calcularDigitoVerificadorJS(base7);
            const msg = document.getElementById("msg-gerar");

            if (dv === null) {
                msg.textContent = "Digite exatamente 7 dígitos numéricos para calcular o verificador.";
                msg.className = "msg err";
                return;
            }

            input.value = base7 + String(dv);
            msg.textContent = `Dígito verificador calculado: ${dv} -> ${input.value}`;
            msg.className = "msg ok";
        });
    }

    const btnGerar = document.getElementById("btn-gerar");
    if (btnGerar) {
        btnGerar.addEventListener("click", () => {
            if (!wasmPronto) return;

            const id = document.getElementById("ean-input").value.trim();
            const margem = Number(document.getElementById("margem-input").value);
            const area = Number(document.getElementById("area-input").value);
            const altura = Number(document.getElementById("altura-input").value);
            const msg = document.getElementById("msg-gerar");

            const saidaVirtual = "/saida.pbm";
            try {
                Module.FS.unlink(saidaVirtual);
            } catch (_) {}

            const code = Module.ccall(
                "web_gerar",
                "number",
                ["string", "number", "number", "number", "string"],
                [id, margem, area, altura, saidaVirtual]
            );

            const detalhe = Module.ccall("web_ultima_mensagem", "string", [], []);
            if (code !== 0) {
                msg.textContent = `Erro: ${detalhe}`;
                msg.className = "msg err";
                return;
            }

            const bytes = Module.FS.readFile(saidaVirtual, { encoding: "binary" });
            ultimoPbmBytes = bytes;
            const texto = new TextDecoder().decode(bytes);
            desenharPbmNoCanvas(texto);

            msg.textContent = `Gerado com sucesso: ${detalhe}`;
            msg.className = "msg ok";

            const btnBaixar = document.getElementById("btn-baixar");
            if (btnBaixar) btnBaixar.disabled = false;

            const btnTestar = document.getElementById("btn-testar-gerado");
            if (btnTestar) btnTestar.disabled = false;
        });
    }

    const btnBaixar = document.getElementById("btn-baixar");
    if (btnBaixar) {
        btnBaixar.addEventListener("click", () => {
            if (!ultimoPbmBytes) return;
            const blob = new Blob([ultimoPbmBytes], { type: "image/x-portable-bitmap" });
            const url = URL.createObjectURL(blob);
            const a = document.createElement("a");
            const id = document.getElementById("ean-input").value.trim() || "codigo";
            a.href = url;
            a.download = `ean8-${id}.pbm`;
            a.click();
            URL.revokeObjectURL(url);
        });
    }

    const btnTestarGerado = document.getElementById("btn-testar-gerado");
    if (btnTestarGerado) {
        btnTestarGerado.addEventListener("click", () => {
            if (!ultimoPbmBytes) return;
            rodarExtracaoDeBytes(ultimoPbmBytes);
        });
    }

    const btnExtrair = document.getElementById("btn-extrair");
    if (btnExtrair) {
        btnExtrair.addEventListener("click", () => {
            const fileInput = document.getElementById("file-pbm");
            const msg = document.getElementById("msg-extrair");
            if (!fileInput || !fileInput.files || fileInput.files.length === 0) {
                if (msg) {
                    msg.textContent = "Selecione um arquivo .pbm primeiro.";
                    msg.className = "msg err";
                }
                return;
            }
            const reader = new FileReader();
            reader.onload = () => {
                rodarExtracaoDeBytes(new Uint8Array(reader.result));
            };
            reader.readAsArrayBuffer(fileInput.files[0]);
        });
    }
});