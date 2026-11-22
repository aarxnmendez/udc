package e2;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import java.util.List;
import org.junit.jupiter.api.Test;

import e2.comparadores.ComparadorCodigoPostal;
import e2.comparadores.ComparadorMetrosCuadrados;
import e2.comparadores.ComparadorNumeroHabitaciones;
import e2.comparadores.ComparadorNumeroPlazasGaraje;
import e2.comparadores.ComparadorPrecioBase;
import e2.comparadores.ComparadorPrecioTotal;

class InmobiliariaTest {

    private Inmobiliaria ejemplo() {
        Inmobiliaria inmo = new Inmobiliaria();

        Anuncio a1 = new Anuncio(3);
        a1.setPrecioBase(300);
        a1.setPreciosGaraje(List.of());
        a1.setNumeroHabitaciones(2);
        a1.setMetrosCuadrados(60);
        a1.setCodigoPostal("20001");

        Anuncio a2 = new Anuncio(1);
        a2.setPrecioBase(500);
        a2.setPreciosGaraje(List.of(50.0));
        a2.setNumeroHabitaciones(4);
        a2.setMetrosCuadrados(100);
        a2.setCodigoPostal("10001");

        Anuncio a3 = new Anuncio(2);
        a3.setPrecioBase(400);
        a3.setPreciosGaraje(List.of(100.0, 100.0));
        a3.setNumeroHabitaciones(1);
        a3.setMetrosCuadrados(40);
        a3.setCodigoPostal("30001");

        inmo.addAnuncio(a1);
        inmo.addAnuncio(a2);
        inmo.addAnuncio(a3);

        return inmo;
    }

    private List<Integer> referencias(Inmobiliaria inmo) {
        return inmo.getAnuncios().stream().map(Anuncio::getNumeroReferencia).toList();
    }

    @Test
    void criterioInicialEsNull() {
        assertNull(new Inmobiliaria().getCriterio());
    }

    @Test
    void reordenarSinCriterioUsaOrdenNatural() {
        Inmobiliaria inmo = ejemplo();
        inmo.reordenar();
        assertEquals(List.of(1, 2, 3), referencias(inmo));
    }

    @Test
    void reordenarPorPrecioBase() {
        Inmobiliaria inmo = ejemplo();
        inmo.setCriterio(new ComparadorPrecioBase());
        inmo.reordenar();
        assertEquals(List.of(3, 2, 1), referencias(inmo));
    }

    @Test
    void reordenarPorPrecioTotal() {
        Inmobiliaria inmo = ejemplo();
        inmo.setCriterio(new ComparadorPrecioTotal());
        inmo.reordenar();
        assertEquals(List.of(3, 1, 2), referencias(inmo));
    }

    @Test
    void reordenarPorMetrosCuadrados() {
        Inmobiliaria inmo = ejemplo();
        inmo.setCriterio(new ComparadorMetrosCuadrados());
        inmo.reordenar();
        assertEquals(List.of(2, 3, 1), referencias(inmo));
    }

    @Test
    void reordenarPorNumeroHabitaciones() {
        Inmobiliaria inmo = ejemplo();
        inmo.setCriterio(new ComparadorNumeroHabitaciones());
        inmo.reordenar();
        assertEquals(List.of(2, 3, 1), referencias(inmo));
    }

    @Test
    void reordenarPorNumeroPlazasGaraje() {
        Inmobiliaria inmo = ejemplo();
        inmo.setCriterio(new ComparadorNumeroPlazasGaraje());
        inmo.reordenar();
        assertEquals(List.of(3, 1, 2), referencias(inmo));
    }

    @Test
    void reordenarPorCodigoPostal() {
        Inmobiliaria inmo = ejemplo();
        inmo.setCriterio(new ComparadorCodigoPostal());
        inmo.reordenar();
        assertEquals(List.of(1, 3, 2), referencias(inmo));
    }

    @Test
    void reordenarPorCodigoPostalConValoresNulos() {
        Inmobiliaria inmo = new Inmobiliaria();

        Anuncio sinCp = new Anuncio(1);
        sinCp.setCodigoPostal(null);

        Anuncio conCp = new Anuncio(2);
        conCp.setCodigoPostal("15001");

        inmo.addAnuncio(conCp);
        inmo.addAnuncio(sinCp);

        inmo.setCriterio(new ComparadorCodigoPostal());
        inmo.reordenar();

        assertEquals(List.of(1, 2), referencias(inmo));
    }
}
