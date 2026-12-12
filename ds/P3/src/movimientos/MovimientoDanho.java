package movimientos;

import arena.Criatura;
import eventos.ObservadorCombate;

public class MovimientoDanho extends Movimiento {

  private final int potencia;

  public MovimientoDanho (String nombre, int potencia) {
    super(nombre);
    if (potencia <= 0) throw new IllegalArgumentException("La potencia debe ser positiva");
    this.potencia = potencia;
  }

  @Override
  public int calcularDanho (Criatura usuario, Criatura rival) {
    return Math.max(1, potencia * usuario.getAtaque() / (2 * rival.getDefensa()));
  }

  @Override
  public void usar (Criatura usuario, Criatura rival, ObservadorCombate obs) {
    int danho = calcularDanho(usuario, rival);
    rival.recibirDanho(danho);
    obs.danhoRecibido(rival, danho);
    if (rival.estaDebilitada()) obs.criaturaDebilitada(rival);
  }

  // Getters
  public int getPotencia () { return this.potencia; }
}
