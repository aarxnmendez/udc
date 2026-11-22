package e2;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

public class Inmobiliaria {

    private final List<Anuncio> anuncios = new ArrayList<>();
    private Comparator<Anuncio> criterio;

    public List<Anuncio> getAnuncios() {
        return Collections.unmodifiableList(anuncios);
    }
    public Comparator<Anuncio> getCriterio() {
        return criterio;
    }

    public void setCriterio(Comparator<Anuncio> criterio) {
        this.criterio = criterio;
    }

    public Inmobiliaria() { 
        this.criterio = null;
    }

    public void addAnuncio(Anuncio anuncio) {
        anuncios.add(anuncio);
    }

    public void reordenar() {
        if (criterio == null) Collections.sort(anuncios);
        else Collections.sort(anuncios, criterio);
    }
}
