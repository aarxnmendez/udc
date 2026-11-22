package e2;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;
import org.junit.jupiter.api.Test;

class AnuncioTest {

    private Anuncio anuncio(int numeroReferencia) {
        Anuncio a = new Anuncio(numeroReferencia);
        a.setPrecioBase(500);
        a.setPreciosGaraje(List.of(50.0, 50.0));
        a.setNumeroHabitaciones(3);
        a.setMetrosCuadrados(80);
        a.setCodigoPostal("15001");
        return a;
    }

    @Test
    void gettersYSetters() {
        Anuncio a = anuncio(1);

        assertEquals(1, a.getNumeroReferencia());
        assertEquals(500, a.getPrecioBase());
        assertEquals(List.of(50.0, 50.0), a.getPreciosGaraje());
        assertEquals(3, a.getNumeroHabitaciones());
        assertEquals(2, a.getNumeroPlazasGaraje());
        assertEquals(80, a.getMetrosCuadrados());
        assertEquals("15001", a.getCodigoPostal());
    }

    @Test
    void getPreciosGarajeNoModificable() {
        Anuncio a = anuncio(1);
        UnsupportedOperationException ex = assertThrows(
            UnsupportedOperationException.class,
            () -> a.getPreciosGaraje().add(10.0));
        assertNotNull(ex);
    }

    @Test
    void getPrecioTotal() {
        Anuncio a = anuncio(1);
        assertEquals(600, a.getPrecioTotal());

        Anuncio sinGaraje = anuncio(2);
        sinGaraje.setPreciosGaraje(List.of());
        assertEquals(500, sinGaraje.getPrecioTotal());
    }

    @Test
    void compareToUsaNumeroReferencia() {
        Anuncio a1 = anuncio(100);
        Anuncio a2 = anuncio(250);

        assertTrue(a1.compareTo(a2) < 0);
        assertTrue(a2.compareTo(a1) > 0);
        assertEquals(0, a1.compareTo(anuncio(100)));
    }

    @Test
    void equalsIgnoraNumeroReferencia() {
        Anuncio a1 = anuncio(100);
        Anuncio a2 = anuncio(999);

        assertEquals(a1, a2);
        assertEquals(a1.hashCode(), a2.hashCode());
    }

    @Test
    void equalsDistingueOtrosAtributos() {
        Anuncio base = anuncio(100);

        Anuncio distintoPrecio = anuncio(100);
        distintoPrecio.setPrecioBase(700);
        assertNotEquals(base, distintoPrecio);

        Anuncio distintoGaraje = anuncio(100);
        distintoGaraje.setPreciosGaraje(List.of(10.0));
        assertNotEquals(base, distintoGaraje);

        Anuncio distintasHabitaciones = anuncio(100);
        distintasHabitaciones.setNumeroHabitaciones(5);
        assertNotEquals(base, distintasHabitaciones);

        Anuncio distintosMetros = anuncio(100);
        distintosMetros.setMetrosCuadrados(999);
        assertNotEquals(base, distintosMetros);

        Anuncio distintoCP = anuncio(100);
        distintoCP.setCodigoPostal("99999");
        assertNotEquals(base, distintoCP);
    }

    @Test
    void equalsConNullYOtroTipo() {
        Anuncio a1 = anuncio(1);

        assertNotEquals(a1, null);
        assertNotEquals(a1, "no soy un anuncio");
        assertEquals(a1, a1);
    }
}
